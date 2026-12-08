cmake_minimum_required(VERSION 3.28)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # lets the editor find include paths

# The libraries are in the dev container image, at pinned versions (see .devcontainer/Dockerfile),
# so the build needs no internet. See docs/adr/0011-libraries-in-the-image.md.
set(DEPS /opt/deps)

# LodePNG, to write PNG files. It has no CMake file: we build its single source file ourselves.
add_library(lodepng ${DEPS}/lodepng/lodepng.cpp)
target_include_directories(lodepng PUBLIC ${DEPS}/lodepng)

# stb, to write JPEG files (and read them back in tests).
# Header only: each .cpp that needs it defines its implementation.
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${DEPS}/stb)

# nlohmann/json, to read scene files and, later, network messages. Header only.
# See docs/adr/0012-json-with-nlohmann.md.
add_library(nlohmann_json INTERFACE)
target_include_directories(nlohmann_json INTERFACE ${DEPS}/nlohmann)

# Library: the code we test.
add_library(raytracer_core src/math/vector.cpp src/geometry/ray.cpp src/render/camera.cpp src/render/trace.cpp src/image/image.cpp src/io/png_saver.cpp src/io/rgb_bytes.cpp src/io/jpeg_saver.cpp src/io/obj_reader.cpp src/io/scene_reader.cpp src/colour/colour.cpp src/geometry/sphere.cpp src/geometry/plane.cpp src/geometry/triangle.cpp src/scene/scene.cpp src/material/flat_material.cpp src/material/lambert_material.cpp src/light/light.cpp)
target_include_directories(raytracer_core PUBLIC src)
# PRIVATE: our code uses LodePNG but does not pass it on, so main.cpp cannot include lodepng.h.
target_link_libraries(raytracer_core PRIVATE lodepng stb nlohmann_json)

# Program: the Hello World demo.
add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_core)

# Tests (Catch2, version fixed).
include(CTest)
add_subdirectory(${DEPS}/catch2 ${CMAKE_BINARY_DIR}/catch2)
list(APPEND CMAKE_MODULE_PATH ${DEPS}/catch2/extras)

add_executable(raytracer_tests tests/float_test.cpp tests/math/vector_test.cpp tests/geometry/ray_test.cpp tests/render/camera_test.cpp tests/render/trace_test.cpp tests/render/render_test.cpp tests/image/image_test.cpp tests/colour/colour_test.cpp tests/geometry/sphere_test.cpp tests/io/png_saver_test.cpp tests/io/rgb_bytes_test.cpp tests/io/jpeg_saver_test.cpp tests/io/obj_reader_test.cpp tests/io/scene_reader_test.cpp tests/material/flat_material_test.cpp tests/light/light_test.cpp tests/material/lambert_material_test.cpp tests/geometry/plane_test.cpp tests/geometry/triangle_test.cpp tests/scene/scene_test.cpp)
# The PNG and JPEG tests read their files back, so they link LodePNG and stb too.
target_link_libraries(raytracer_tests PRIVATE raytracer_core lodepng stb Catch2::Catch2WithMain)
target_include_directories(raytracer_tests PRIVATE tests)

include(Catch)
catch_discover_tests(raytracer_tests)
