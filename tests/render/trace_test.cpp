#include <catch2/catch_test_macros.hpp>

#include <memory>

#include "geometry/plane.hpp"
#include "geometry/sphere.hpp"
#include "geometry/triangle.hpp"
#include "light/light.hpp"
#include "material/flat_material.hpp"
#include "material/lambert_material.hpp"
#include "render/trace.hpp"
#include "scene/scene.hpp"
#include "test_helpers.hpp"

// A white light behind the eye. The flat material ignores it.
const Light traceLight(Vector(0, 0, 1), Colour(1, 1, 1));
// In every test, the camera ray from the course: from (0, 0, -1) along +z.
const Ray traceRay(Vector(0, 0, -1), Vector(0, 0, 1));

// Orange, not red, so the test proves the colour comes from the sphere's material.
TEST_CASE("a ray that hits the sphere gets its material's colour", "[trace]") {
    auto orange = std::make_shared<FlatMaterial>(Colour(1, 0.5, 0));
    Scene scene(traceLight);
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, orange));

    requireColoursEqual(trace(traceRay, scene), Colour(1, 0.5, 0));
}

// Sphere at (6, 0, 9), radius 5: delta = -44, the ray misses it (see sphere_test.cpp).
TEST_CASE("a ray that misses everything gets black", "[trace]") {
    auto orange = std::make_shared<FlatMaterial>(Colour(1, 0.5, 0));
    Scene scene(traceLight);
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, orange));

    requireColoursEqual(trace(traceRay, scene), Colour(0, 0, 0));
}

TEST_CASE("a ray that misses everything gets the scene's background", "[trace]") {
    Scene scene(traceLight, Colour(0.45, 0.62, 0.85));

    requireColoursEqual(trace(traceRay, scene), Colour(0.45, 0.62, 0.85));
}

// Same sphere: hit at (0, 0, 4), normal (0, 0, -1).
// The light goes along (-3, 0, 4). Towards it: (3, 0, -4) / 5 = (0.6, 0, -0.8). N . L = 0.8.
// Proves trace gives the material the hit and the scene's light.
TEST_CASE("a ray that hits a lambert sphere gets its colour dimmed by N . L", "[trace]") {
    auto orange = std::make_shared<LambertMaterial>(Colour(1, 0.5, 0));
    Scene scene(Light(Vector(-3, 0, 4), Colour(1, 1, 1)));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, orange));

    requireColoursEqual(trace(traceRay, scene), Colour(0.8, 0.4, 0));
}

// The sphere is hit at t = 5, the wall behind it at t = 21 (see scene_test.cpp).
// The wall is added first, so a trace that shades the first shape it finds gets grey.
TEST_CASE("a ray gets the colour of the nearest shape", "[trace]") {
    auto orange = std::make_shared<FlatMaterial>(Colour(1, 0.5, 0));
    auto grey = std::make_shared<FlatMaterial>(Colour(0.8, 0.8, 0.8));
    Scene scene(traceLight);
    scene.add(std::make_unique<Plane>(Vector(0, 0, 20), Vector(0, 0, -1), grey));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, orange));

    requireColoursEqual(trace(traceRay, scene), Colour(1, 0.5, 0));
}

// --- Shadows, ambient and mirrors (RFC part 02)

// The floor y = -5, facing up. The ray from (0, 0, -1) along (0, -1, 1) meets it at t = 5, P = (0, -5, 4)
// (see plane_test.cpp). The sun goes straight down: towards it is (0, 1, 0), so N . L = 1.
const Ray floorRay(Vector(0, 0, -1), Vector(0, -1, 1));
const Light sunAbove(Vector(0, -1, 0), Colour(1, 1, 1));
const Colour sky(0.45, 0.62, 0.85);

// Nothing between P and the sun: lit. 0.8 x (0.1 + 1) = 0.88.
// The shadow ray starts on the floor: the floor at t = 0 must not count.
TEST_CASE("a lit point gets ambient plus sunlight", "[trace]") {
    auto grey = std::make_shared<LambertMaterial>(Colour(0.8, 0.8, 0.8));
    Scene scene(sunAbove, Colour(0, 0, 0), 0.1);
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), grey));

    requireColoursEqual(trace(floorRay, scene), Colour(0.88, 0.88, 0.88));
}

// A mirror ball, centre (0, 0, 4), radius 1, right above P: the shadow ray up from P hits it at y = -1.
// The camera ray passes 3.5 from its centre (closest at (0, -2.5, 1.5)), so it misses the ball.
// In shadow: 0.8 x 0.1 = 0.08. A mirror blocks the sun like any shape.
TEST_CASE("a point with a shape between it and the sun is in shadow", "[trace]") {
    auto grey = std::make_shared<LambertMaterial>(Colour(0.8, 0.8, 0.8));
    auto mirror = std::make_shared<LambertMaterial>(Colour(1, 1, 1), 1.0);
    Scene scene(sunAbove, Colour(0, 0, 0), 0.1);
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), grey));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 4), 1, mirror));

    requireColoursEqual(trace(floorRay, scene), Colour(0.08, 0.08, 0.08));
}

// Corners a, c, b of triangle_test.cpp: normal (0, 0, 1), facing away from the ray along +z.
// The sun goes along (0, 0, 1): towards it is (0, 0, -1).
// Normal as given: N . L = -1, black. Turned towards the ray, (0, 0, -1): N . L = 1, full orange.
TEST_CASE("a triangle seen from behind is lit like its front", "[trace]") {
    auto orange = std::make_shared<LambertMaterial>(Colour(1, 0.5, 0));
    Scene scene(Light(Vector(0, 0, 1), Colour(1, 1, 1)));
    scene.add(std::make_unique<Triangle>(Vector(0, 0, 5), Vector(2, 0, 5), Vector(0, 2, 5), orange));

    requireColoursEqual(trace(Ray(Vector(0.5, 0.5, 1), Vector(0, 0, 1)), scene), Colour(1, 0.5, 0));
}

// Set 1's floor: colour 0.5, reflectivity 0.3, ambient 0.1. Own colour: 0.5 x (0.1 + 1) = 0.55.
// Reflected direction: D = (0, -1, 1) / sqrt 2, N = (0, 1, 0), R = D - 2 (D . N) N = (0, 1, 1) / sqrt 2: up, to the sky.
// 0.55 + 0.3 x (0.45, 0.62, 0.85) = (0.685, 0.736, 0.805).
TEST_CASE("a polished floor adds the sky it reflects", "[trace]") {
    auto polished = std::make_shared<LambertMaterial>(Colour(0.5, 0.5, 0.5), 0.3);
    Scene scene(sunAbove, sky, 0.1, 1);
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), polished));

    requireColoursEqual(trace(floorRay, scene), Colour(0.685, 0.736, 0.805));
}

// reflections 0: no bounce left, so no reflected ray. Own colour only: 0.55.
TEST_CASE("with no reflections left, a polished floor shows only its own colour", "[trace]") {
    auto polished = std::make_shared<LambertMaterial>(Colour(0.5, 0.5, 0.5), 0.3);
    Scene scene(sunAbove, sky, 0.1, 0);
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), polished));

    requireColoursEqual(trace(floorRay, scene), Colour(0.55, 0.55, 0.55));
}
