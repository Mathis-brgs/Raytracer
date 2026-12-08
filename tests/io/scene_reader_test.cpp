#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <string>

#include "geometry/hit_info.hpp"
#include "io/scene_reader.hpp"
#include "test_helpers.hpp"

// The settings of the client's set 1, with the objects given by each test.
// R"( ... )" is a raw string: the quotes inside need no backslash.
static std::string sceneWith(const std::string& objects) {
    return R"({
  "image": { "width": 320, "height": 180 },
  "camera": {
    "eye": { "x": 0, "y": 0, "z": -1 },
    "screenCentre": { "x": 0, "y": 0, "z": 0 },
    "screenWidth": 1
  },
  "reflections": 4,
  "ambient": 0.1,
  "background": { "r": 0.45, "g": 0.62, "b": 0.85 },
  "sun": { "direction": { "x": 1, "y": -1.5, "z": 0.8 } },
  "objects": [)" + objects + "]}";
}

static const std::map<std::string, std::string> noModels;
// Along +z from the camera's eye.
static const Ray forwardRay(Vector(0, 0, -1), Vector(0, 0, 1));

TEST_CASE("parseScene: reads the image, camera, sky, sun, ambient and reflections", "[scene-reader]") {
    SceneFile file = parseScene(sceneWith(""), noModels);

    REQUIRE(file.width == 320);
    REQUIRE(file.height == 180);
    // In a 1 x 1 image, the ray goes from the eye to the screen centre: (0, 0, 1).
    requireVectorsEqual(file.camera.rayThroughPixel(0, 0, 1, 1).direction(), Vector(0, 0, 1));
    requireColoursEqual(file.scene.background(), Colour(0.45, 0.62, 0.85));
    requireVectorsEqual(file.scene.light().direction(), Vector(1, -1.5, 0.8));
    REQUIRE(file.scene.ambient() == 0.1);
    REQUIRE(file.scene.reflections() == 4);
    REQUIRE_FALSE(file.scene.nearestHit(forwardRay).has_value());
}

// Centre (0, 0, 9), radius 5: the ray along +z from (0, 0, -1) hits it at t = 5.
TEST_CASE("parseScene: reads a sphere and its material", "[scene-reader]") {
    SceneFile file = parseScene(sceneWith(R"({
      "type": "sphere", "name": "ball",
      "position": { "x": 0, "y": 0, "z": 9 }, "radius": 5,
      "material": { "colour": { "r": 1, "g": 0.5, "b": 0 }, "reflectivity": 0.3 }
    })"), noModels);

    std::optional<HitInfo> hit = file.scene.nearestHit(forwardRay);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
    REQUIRE(hit->material.reflectivity() == 0.3);
}

// Floor y = -1 facing up. Ray from (0, 0, -1) along (0, -1, 1): t = n . (Q - O) / (n . D) = -1 / -1 = 1.
TEST_CASE("parseScene: reads a plane", "[scene-reader]") {
    SceneFile file = parseScene(sceneWith(R"({
      "type": "plane",
      "position": { "x": 0, "y": -1, "z": 0 }, "normal": { "x": 0, "y": 1, "z": 0 },
      "material": { "colour": { "r": 0.5, "g": 0.5, "b": 0.5 }, "reflectivity": 0.3 }
    })"), noModels);

    std::optional<HitInfo> hit = file.scene.nearestHit(Ray(Vector(0, 0, -1), Vector(0, -1, 1)));
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(1, tolerance));
}

// The model's triangle is in z = 0. position (0, 0, 5) moves it to z = 5.
// Ray from (0.5, 0.5, 0) along +z: t = 5.
TEST_CASE("parseScene: reads a mesh, moved by its position", "[scene-reader]") {
    std::map<std::string, std::string> models = {{"models/tri.obj", "v 0 0 0\nv 2 0 0\nv 0 2 0\nf 1 2 3\n"}};
    SceneFile file = parseScene(sceneWith(R"({
      "type": "mesh", "obj": "models/tri.obj",
      "position": { "x": 0, "y": 0, "z": 5 },
      "material": { "colour": { "r": 0.9, "g": 0.12, "b": 0.1 }, "reflectivity": 0 }
    })"), models);

    std::optional<HitInfo> hit = file.scene.nearestHit(Ray(Vector(0.5, 0.5, 0), Vector(0, 0, 1)));
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
}

TEST_CASE("parseScene: refuses a colour above 1", "[scene-reader]") {
    REQUIRE_THROWS(parseScene(sceneWith(R"({
      "type": "sphere", "position": { "x": 0, "y": 0, "z": 9 }, "radius": 5,
      "material": { "colour": { "r": 1.2, "g": 0.5, "b": 0 }, "reflectivity": 0 }
    })"), noModels));
}

TEST_CASE("parseScene: refuses a radius of 0", "[scene-reader]") {
    REQUIRE_THROWS(parseScene(sceneWith(R"({
      "type": "sphere", "position": { "x": 0, "y": 0, "z": 9 }, "radius": 0,
      "material": { "colour": { "r": 1, "g": 0.5, "b": 0 }, "reflectivity": 0 }
    })"), noModels));
}

TEST_CASE("parseScene: refuses an unknown type of object", "[scene-reader]") {
    REQUIRE_THROWS(parseScene(sceneWith(R"({
      "type": "cone", "position": { "x": 0, "y": 0, "z": 9 },
      "material": { "colour": { "r": 1, "g": 0.5, "b": 0 }, "reflectivity": 0 }
    })"), noModels));
}

TEST_CASE("parseScene: refuses a mesh whose model was not given", "[scene-reader]") {
    REQUIRE_THROWS(parseScene(sceneWith(R"({
      "type": "mesh", "obj": "models/chair.obj", "position": { "x": 0, "y": 0, "z": 0 },
      "material": { "colour": { "r": 1, "g": 0.5, "b": 0 }, "reflectivity": 0 }
    })"), noModels));
}

TEST_CASE("parseScene: refuses a file with a missing field", "[scene-reader]") {
    REQUIRE_THROWS(parseScene(R"({ "image": { "width": 320, "height": 180 } })", noModels));
}

TEST_CASE("parseScene: refuses text that is not JSON", "[scene-reader]") {
    REQUIRE_THROWS(parseScene("not json", noModels));
}

// A scene folder on disk, as the controller gets it: scene.json and models/tri.obj.
static std::filesystem::path writeSceneFolder(const std::string& name, const std::string& objPath) {
    std::filesystem::path folder = std::filesystem::temp_directory_path() / name;
    std::filesystem::create_directories(folder / "models");
    std::ofstream(folder / "models" / "tri.obj") << "v 0 0 0\nv 2 0 0\nv 0 2 0\nf 1 2 3\n";
    std::ofstream(folder / "scene.json") << sceneWith(R"({
      "type": "mesh", "obj": ")" + objPath + R"(", "position": { "x": 0, "y": 0, "z": 5 },
      "material": { "colour": { "r": 0.9, "g": 0.12, "b": 0.1 }, "reflectivity": 0 }
    })");
    return folder;
}

TEST_CASE("readSceneFile: reads the scene and its models from the scene's folder", "[scene-reader]") {
    std::filesystem::path folder = writeSceneFolder("scene_reader_test_ok", "models/tri.obj");

    SceneFile file = readSceneFile((folder / "scene.json").string());

    REQUIRE(file.width == 320);
    REQUIRE(file.scene.nearestHit(Ray(Vector(0.5, 0.5, 0), Vector(0, 0, 1))).has_value());
    std::filesystem::remove_all(folder);
}

TEST_CASE("readSceneFile: refuses a model path that leaves the scene's folder", "[scene-reader]") {
    std::filesystem::path folder = writeSceneFolder("scene_reader_test_dotdot", "../models/tri.obj");

    REQUIRE_THROWS(readSceneFile((folder / "scene.json").string()));
    std::filesystem::remove_all(folder);
}

TEST_CASE("readSceneFile: refuses a file that does not exist", "[scene-reader]") {
    REQUIRE_THROWS(readSceneFile("/no/such/folder/scene.json"));
}
