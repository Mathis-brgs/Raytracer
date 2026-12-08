#include "io/scene_reader.hpp"

#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>

#include <nlohmann/json.hpp>

#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "geometry/triangle.hpp"
#include "io/obj_reader.hpp"
#include "light/light.hpp"
#include "material/lambert_material.hpp"

using nlohmann::json;

// .at() throws when a field is missing, so every field read this way is required.
static Vector readVector(const json& vector) {
    return Vector(vector.at("x").get<double>(), vector.at("y").get<double>(), vector.at("z").get<double>());
}

// RFC part 01: a component outside 0..1 is refused, not clamped.
static Colour readColour(const json& colour) {
    double r = colour.at("r").get<double>();
    double g = colour.at("g").get<double>();
    double b = colour.at("b").get<double>();
    if (r < 0 || r > 1 || g < 0 || g > 1 || b < 0 || b > 1) {
        throw std::runtime_error("A colour component must be between 0 and 1");
    }
    return Colour(r, g, b);
}

static std::shared_ptr<const Material> readMaterial(const json& material) {
    return std::make_shared<LambertMaterial>(readColour(material.at("colour")), material.at("reflectivity").get<double>());
}

SceneFile parseScene(const std::string& text, const std::map<std::string, std::string>& models) {
    try {
        json file = json::parse(text);

        int width = file.at("image").at("width").get<int>();
        int height = file.at("image").at("height").get<int>();
        if (width < 1 || height < 1) {
            throw std::runtime_error("The image must be at least 1 x 1 pixels");
        }

        const json& camera = file.at("camera");
        Camera eye(readVector(camera.at("eye")), readVector(camera.at("screenCentre")), camera.at("screenWidth").get<double>());

        // The format gives the sun no colour: it is white.
        Light sun(readVector(file.at("sun").at("direction")), Colour(1, 1, 1));
        Scene scene(sun, readColour(file.at("background")), file.at("ambient").get<double>(), file.at("reflections").get<int>());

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
                scene.add(std::make_unique<Plane>(position, readVector(object.at("normal")), material));
            } else if (type == "mesh") {
                std::string obj = object.at("obj").get<std::string>();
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

        return SceneFile{width, height, eye, std::move(scene)};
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
            std::filesystem::path objPath(obj);
            // RFC part 01: a scene only uses models in its own folder or below it.
            if (objPath.is_absolute()) {
                throw std::runtime_error("A model path must not be absolute: " + obj);
            }
            for (const auto& part : objPath) {
                if (part == "..") {
                    throw std::runtime_error("A model path must not use '..': " + obj);
                }
            }
            models[obj] = readText(folder / objPath);
        }
    } catch (const json::exception& error) {
        throw std::runtime_error(std::string("Bad scene file: ") + error.what());
    }

    return parseScene(text, models);
}
