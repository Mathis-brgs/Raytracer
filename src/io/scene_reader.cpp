#include "io/scene_reader.hpp"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <vector>

#include <nlohmann/json.hpp>

#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "geometry/triangle.hpp"
#include "io/obj_reader.hpp"
#include "light/light.hpp"
#include "material/lambert_material.hpp"

using nlohmann::json;

// --- Checks of RFC part 01 that come before reading the values

// nlohmann keeps one copy of a repeated field without a word, and part 01 says to refuse it.
// So the parser calls check at every step, and we keep the keys of each object it is inside.
static json parseRefusingRepeats(const std::string& text) {
    std::vector<std::set<std::string>> openObjects;
    auto check = [&openObjects](int, json::parse_event_t event, json& parsed) {
        if (event == json::parse_event_t::object_start) {
            openObjects.push_back({});
        } else if (event == json::parse_event_t::object_end) {
            openObjects.pop_back();
        } else if (event == json::parse_event_t::key) {
            std::string key = parsed.get<std::string>();
            // insert(...).second is false when the key was already there.
            if (!openObjects.back().insert(key).second) {
                throw std::runtime_error("A field appears twice: " + key);
            }
        }
        return true;
    };
    return json::parse(text, check);
}

// "version" is "MAJOR.MINOR", 1.0 when missing. Only major 1 is known.
// Returns true for a newer minor version (1.1 and up): its unknown fields are then ignored.
static bool isNewerMinorVersion(const json& file) {
    if (!file.contains("version")) {
        return false;
    }
    std::string version = file.at("version").get<std::string>();
    std::istringstream in(version);
    int major = 0;
    int minor = 0;
    char dot = ' ';
    if (!(in >> major >> dot >> minor) || dot != '.' || !in.eof()) {
        throw std::runtime_error("version must be \"MAJOR.MINOR\": " + version);
    }
    if (major != 1) {
        throw std::runtime_error("Unknown major version: " + version);
    }
    return minor > 0;
}

// Refuses a field not in known, or only warns about it in a newer minor version.
static void checkFields(const json& object, const std::set<std::string>& known, bool newerMinor, const std::string& where) {
    if (!object.is_object()) {
        throw std::runtime_error(where + " must be an object");
    }
    for (const auto& field : object.items()) {
        if (known.count(field.key()) == 0) {
            if (!newerMinor) {
                throw std::runtime_error("Unknown field in " + where + ": " + field.key());
            }
            std::cerr << "Warning: ignored field in " + where + ": " + field.key() << "\n";
        }
    }
}

static const std::set<std::string> vectorFields = {"x", "y", "z"};
static const std::set<std::string> colourFields = {"r", "g", "b"};

// Every object of the file, against the fields part 01 defines.
static void checkAllFields(const json& file, bool newerMinor) {
    checkFields(file, {"version", "image", "camera", "reflections", "ambient", "background", "sun", "objects"}, newerMinor, "the file");
    checkFields(file.at("image"), {"width", "height"}, newerMinor, "image");
    const json& camera = file.at("camera");
    checkFields(camera, {"eye", "screenCentre", "screenWidth"}, newerMinor, "camera");
    checkFields(camera.at("eye"), vectorFields, newerMinor, "camera.eye");
    checkFields(camera.at("screenCentre"), vectorFields, newerMinor, "camera.screenCentre");
    checkFields(file.at("background"), colourFields, newerMinor, "background");
    checkFields(file.at("sun"), {"direction"}, newerMinor, "sun");
    checkFields(file.at("sun").at("direction"), vectorFields, newerMinor, "sun.direction");

    for (const json& object : file.at("objects")) {
        std::string type = object.at("type").get<std::string>();
        std::set<std::string> known = {"type", "name", "position", "material"};
        if (type == "sphere") {
            known.insert("radius");
        } else if (type == "plane") {
            known.insert("normal");
            checkFields(object.at("normal"), vectorFields, newerMinor, type + ".normal");
        } else if (type == "mesh") {
            known.insert("obj");
        }
        checkFields(object, known, newerMinor, type);
        checkFields(object.at("position"), vectorFields, newerMinor, type + ".position");
        checkFields(object.at("material"), {"colour", "reflectivity"}, newerMinor, type + ".material");
        checkFields(object.at("material").at("colour"), colourFields, newerMinor, type + ".material.colour");
    }
}

// RFC part 01: a scene only uses models in its own folder or below it.
static void checkModelPath(const std::string& obj) {
    std::filesystem::path path(obj);
    if (path.is_absolute()) {
        throw std::runtime_error("A model path must not be absolute: " + obj);
    }
    for (const auto& part : path) {
        if (part == "..") {
            throw std::runtime_error("A model path must not use '..': " + obj);
        }
    }
}

// --- Reading the values

// .at() throws when a field is missing, so every field read this way is required.
static Vector readVector(const json& vector) {
    return Vector(vector.at("x").get<double>(), vector.at("y").get<double>(), vector.at("z").get<double>());
}

static Vector readNonZeroVector(const json& vector, const std::string& what) {
    Vector v = readVector(vector);
    if (v.x() == 0 && v.y() == 0 && v.z() == 0) {
        throw std::runtime_error(what + " must not be zero");
    }
    return v;
}

static double readNumberBetween(const json& value, double low, double high, const std::string& what) {
    double number = value.get<double>();
    if (number < low || number > high) {
        throw std::runtime_error(what + " must be between " + std::to_string(low) + " and " + std::to_string(high));
    }
    return number;
}

// Every number is a double in JSON: an integer field must hold a whole number.
static int readWholeNumber(const json& value, const std::string& what) {
    double number = value.get<double>();
    if (number != std::floor(number)) {
        throw std::runtime_error(what + " must be a whole number");
    }
    return static_cast<int>(number);
}

// A component outside 0..1 is refused, not clamped.
static Colour readColour(const json& colour) {
    return Colour(readNumberBetween(colour.at("r"), 0, 1, "A colour component"),
                  readNumberBetween(colour.at("g"), 0, 1, "A colour component"),
                  readNumberBetween(colour.at("b"), 0, 1, "A colour component"));
}

static std::shared_ptr<const Material> readMaterial(const json& material) {
    return std::make_shared<LambertMaterial>(readColour(material.at("colour")),
                                             readNumberBetween(material.at("reflectivity"), 0, 1, "reflectivity"));
}

static Camera readCamera(const json& camera) {
    Vector eye = readVector(camera.at("eye"));
    Vector screenCentre = readVector(camera.at("screenCentre"));
    Vector forward = screenCentre - eye;
    if (forward.x() == 0 && forward.y() == 0 && forward.z() == 0) {
        throw std::runtime_error("camera.screenCentre must not be equal to camera.eye");
    }
    // Looking straight up or down, a level screen has no meaning.
    if (forward.x() == 0 && forward.z() == 0) {
        throw std::runtime_error("The camera must not look straight up or straight down");
    }
    double screenWidth = camera.at("screenWidth").get<double>();
    if (screenWidth <= 0) {
        throw std::runtime_error("camera.screenWidth must be above 0");
    }
    return Camera(eye, screenCentre, screenWidth);
}

SceneFile parseScene(const std::string& text, const std::map<std::string, std::string>& models) {
    try {
        json file = parseRefusingRepeats(text);
        checkAllFields(file, isNewerMinorVersion(file));

        int width = readWholeNumber(file.at("image").at("width"), "image.width");
        int height = readWholeNumber(file.at("image").at("height"), "image.height");
        if (width < 1 || height < 1) {
            throw std::runtime_error("The image must be at least 1 x 1 pixels");
        }
        Camera camera = readCamera(file.at("camera"));

        int reflections = readWholeNumber(file.at("reflections"), "reflections");
        if (reflections < 0) {
            throw std::runtime_error("reflections must not be negative");
        }
        double ambient = readNumberBetween(file.at("ambient"), 0, 1, "ambient");
        // The format gives the sun no colour: it is white.
        Light sun(readNonZeroVector(file.at("sun").at("direction"), "sun.direction"), Colour(1, 1, 1));
        Scene scene(sun, readColour(file.at("background")), ambient, reflections);

        for (const json& object : file.at("objects")) {
            std::string type = object.at("type").get<std::string>();
            Vector position = readVector(object.at("position"));
            std::shared_ptr<const Material> material = readMaterial(object.at("material"));

            if (type == "sphere") {
                double radius = object.at("radius").get<double>();
                if (radius <= 0) {
                    throw std::runtime_error("A sphere's radius must be above 0");
                }
                scene.add(std::make_unique<Sphere>(position, radius, material));
            } else if (type == "plane") {
                scene.add(std::make_unique<Plane>(position, readNonZeroVector(object.at("normal"), "plane.normal"), material));
            } else if (type == "mesh") {
                std::string obj = object.at("obj").get<std::string>();
                checkModelPath(obj);
                auto model = models.find(obj);
                if (model == models.end()) {
                    throw std::runtime_error("No model given for " + obj);
                }
                // position moves the model, and nothing else.
                std::istringstream lines(model->second);
                for (const auto& corners : readObj(lines)) {
                    scene.add(std::make_unique<Triangle>(position + corners[0], position + corners[1], position + corners[2], material));
                }
            } else {
                throw std::runtime_error("Unknown object type: " + type);
            }
        }

        return SceneFile{width, height, camera, std::move(scene)};
    } catch (const json::exception& error) {
        // A missing field, a wrong type, or text that is not JSON.
        throw std::runtime_error(std::string("Bad scene file: ") + error.what());
    }
}

static std::string readText(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Cannot read " + path.string());
    }
    std::stringstream text;
    text << in.rdbuf();
    return text.str();
}

SceneFile readSceneFile(const std::string& path) {
    std::filesystem::path folder = std::filesystem::path(path).parent_path();
    std::string text = readText(path);

    // Reads the OBJ file of every mesh, so that parseScene finds them by their "obj" path.
    std::map<std::string, std::string> models;
    try {
        // In a variable: looping over json::parse(text).at(...) would loop over a temporary already destroyed.
        json file = json::parse(text);
        for (const json& object : file.at("objects")) {
            if (object.at("type").get<std::string>() != "mesh") {
                continue;
            }
            std::string obj = object.at("obj").get<std::string>();
            checkModelPath(obj);
            models[obj] = readText(folder / obj);
        }
    } catch (const json::exception& error) {
        throw std::runtime_error(std::string("Bad scene file: ") + error.what());
    }

    return parseScene(text, models);
}
