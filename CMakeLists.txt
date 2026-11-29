cmake_minimum_required(VERSION 3.28)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # lets the editor find include paths

include(FetchContent)

# LodePNG, to write PNG files. It has no release tags, so it is pinned to one exact commit.
# It has no CMake file either: we build its single source file ourselves.
FetchContent_Declare(
  lodepng
  URL https://github.com/lvandeve/lodepng/archive/7b2893e35891c0c85bee5595caafaf3c2044b409.tar.gz
)
FetchContent_MakeAvailable(lodepng)
add_library(lodepng ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepng PUBLIC ${lodepng_SOURCE_DIR})

# stb, to write JPEG files (and read them back in tests). No releases, so pinned to one commit.
# Header only: each .cpp that needs it defines its implementation.
FetchContent_Declare(
  stb
  URL https://github.com/nothings/stb/archive/6b5799bae8a1fe3792691ef4b72ae26434c3e799.tar.gz
)
FetchContent_MakeAvailable(stb)
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${stb_SOURCE_DIR})

# Library: the code we test.
add_library(raytracer_core src/math/vector.cpp src/geometry/ray.cpp src/render/camera.cpp src/render/trace.cpp src/image/image.cpp src/io/png_saver.cpp src/io/rgb_bytes.cpp src/io/jpeg_saver.cpp src/colour/colour.cpp src/geometry/sphere.cpp src/geometry/plane.cpp src/geometry/triangle.cpp src/scene/scene.cpp src/material/flat_material.cpp src/material/lambert_material.cpp src/light/light.cpp)
target_include_directories(raytracer_core PUBLIC src)
# PRIVATE: our code uses LodePNG but does not pass it on, so main.cpp cannot include lodepng.h.
target_link_libraries(raytracer_core PRIVATE lodepng stb)

# Program: the Hello World demo.
add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_core)

# Tests (Catch2, version fixed).
include(CTest)
FetchContent_Declare(
  Catch2
  URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.7.1.tar.gz
)
FetchContent_MakeAvailable(Catch2)
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)

add_executable(raytracer_tests tests/float_test.cpp tests/math/vector_test.cpp tests/geometry/ray_test.cpp tests/render/camera_test.cpp tests/render/trace_test.cpp tests/render/render_test.cpp tests/image/image_test.cpp tests/colour/colour_test.cpp tests/geometry/sphere_test.cpp tests/io/png_saver_test.cpp tests/io/rgb_bytes_test.cpp tests/io/jpeg_saver_test.cpp tests/material/flat_material_test.cpp tests/light/light_test.cpp tests/material/lambert_material_test.cpp tests/geometry/plane_test.cpp tests/geometry/triangle_test.cpp tests/scene/scene_test.cpp)
# The PNG and JPEG tests read their files back, so they link LodePNG and stb too.
target_link_libraries(raytracer_tests PRIVATE raytracer_core lodepng stb Catch2::Catch2WithMain)
target_include_directories(raytracer_tests PRIVATE tests)

include(Catch)
catch_discover_tests(raytracer_tests)
