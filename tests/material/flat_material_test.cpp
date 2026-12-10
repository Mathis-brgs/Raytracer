#include <catch2/catch_test_macros.hpp>

#include "geometry/hit_info.hpp"
#include "light/light.hpp"
#include "material/flat_material.hpp"
#include "test_helpers.hpp"

// Orange, not red, so the test proves the colour comes from the material.
// The light is below the surface and the point is in shadow, so a lit material would be dark: the flat one ignores it.
// t (the distance along the ray) does not matter to the shading, so it is just 1.
TEST_CASE("a flat material shades with its own colour, whatever the light", "[material]") {
    FlatMaterial material(Colour(1, 0.5, 0));
    HitInfo hit{1, Vector(0, 0, 0), Vector(0, 1, 0), material};
    Light light(Vector(0, -5, 0), Colour(1, 1, 1));

    requireColoursEqual(material.shade(hit, light, 0, true), Colour(1, 0.5, 0));
}

TEST_CASE("a flat material does not reflect", "[material]") {
    FlatMaterial material(Colour(1, 0.5, 0));

    REQUIRE(material.reflectivity() == 0.0);
}
