#pragma once

#include <map>
#include <string>

#include "render/camera.hpp"
#include "scene/scene.hpp"

// What a scene file holds (RFC part 01): the image size, the camera, and the scene.
struct SceneFile {
    int width;
    int height;
    Camera camera;
    Scene scene;
};

// Reads a scene from its JSON text. models: the text of each OBJ file, by its "obj" path,
// as the worker receives them (RFC part 04). Every surface is a LambertMaterial, lit by a white sun.
// Throws std::runtime_error when the file breaks a rule of RFC part 01.
SceneFile parseScene(const std::string& json, const std::map<std::string, std::string>& models);

// Reads a scene file and the OBJ files it names, from the scene file's folder.
// Refuses an "obj" path that is absolute or uses "..".
SceneFile readSceneFile(const std::string& path);
