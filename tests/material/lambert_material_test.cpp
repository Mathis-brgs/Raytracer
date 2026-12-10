#include <catch2/catch_test_macros.hpp>

#include "geometry/hit_info.hpp"
#include "light/light.hpp"
#include "material/lambert_material.hpp"
#include "test_helpers.hpp"

// In every test, the surface is hit at the origin and faces up: normal (0, 1, 0).
// t (the distance along the ray) does not matter to the shading, so it is just 1.
// Orange, so the tests show each channel is scaled by the same amount.
const Colour lambertOrange(1, 0.5, 0);
const Colour white(1, 1, 1);

// The light goes straight down, (0, -5, 0). Towards it is the opposite way: (0, 1, 0). N . L = 1: full colour.
TEST_CASE("lambert: a light straight above gives the full colour", "[material]") {
    LambertMaterial material(lambertOrange);
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(0, -5, 0), white);

    requireColoursEqual(material.shade(hit, light, 0, false), Colour(1, 0.5, 0));
}

// The light goes along (-4, -3, 0). Towards it: (4, 3, 0), length 5, so (0.8, 0.6, 0). N . L = 0.6.
TEST_CASE("lambert: a light at a slant dims the colour by N . L", "[material]") {
    LambertMaterial material(lambertOrange);
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(-4, -3, 0), white);

    requireColoursEqual(material.shade(hit, light, 0, false), Colour(0.6, 0.3, 0));
}

// The light goes along (-7, 0, 0). Towards it: (1, 0, 0). N . L = 0: the light grazes the surface.
TEST_CASE("lambert: a light level with the surface gives black", "[material]") {
    LambertMaterial material(lambertOrange);
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(-7, 0, 0), white);

    requireColoursEqual(material.shade(hit, light, 0, false), Colour(0, 0, 0));
}

// The light goes up, (0, 5, 0). Towards it: (0, -1, 0). N . L = -1. A negative amount of light makes no sense: black.
TEST_CASE("lambert: a light behind the surface gives black, not a negative colour", "[material]") {
    LambertMaterial material(lambertOrange);
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(0, 5, 0), white);

    requireColoursEqual(material.shade(hit, light, 0, false), Colour(0, 0, 0));
}

// RFC part 02, 2.2: lit, the colour is c x (ambient + max(0, N . L)).
// The light goes along (-4, -3, 0): N . L = 0.6, as above. 0.1 + 0.6 = 0.7.
TEST_CASE("lambert: ambient is added to the sunlight", "[material]") {
    LambertMaterial material(lambertOrange);
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(-4, -3, 0), white);

    requireColoursEqual(material.shade(hit, light, 0.1, false), Colour(0.7, 0.35, 0));
}

// In shadow, the colour is c x ambient: the sun no longer counts, even straight above.
TEST_CASE("lambert: in shadow, only ambient is left", "[material]") {
    LambertMaterial material(lambertOrange);
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(0, -5, 0), white);

    requireColoursEqual(material.shade(hit, light, 0.1, true), Colour(0.1, 0.05, 0));
}

// Light behind the surface: max(0, N . L) = 0, so ambient is not reduced.
TEST_CASE("lambert: a light behind the surface leaves ambient", "[material]") {
    LambertMaterial material(lambertOrange);
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(0, 5, 0), white);

    requireColoursEqual(material.shade(hit, light, 0.1, false), Colour(0.1, 0.05, 0));
}

TEST_CASE("lambert: a material keeps its reflectivity, 0 when not given", "[material]") {
    REQUIRE(LambertMaterial(lambertOrange, 0.3).reflectivity() == 0.3);
    REQUIRE(LambertMaterial(lambertOrange).reflectivity() == 0.0);
}
