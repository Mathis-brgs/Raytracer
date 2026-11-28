#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <optional>

#include "geometry/hit_info.hpp"
#include "geometry/triangle.hpp"
#include "material/flat_material.hpp"
#include "test_helpers.hpp"

// In the plane z = 5, right angle at a. Normal: (0, 2, 0) x (2, 0, 0) = (0, 0, -4), so (0, 0, -1).
const Vector a(0, 0, 5);
const Vector b(0, 2, 5);
const Vector c(2, 0, 5);
const auto red = std::make_shared<FlatMaterial>(Colour(1, 0, 0));

// t = n . (a - O) / (n . D) = -4 / -1 = 4.
TEST_CASE("a ray through the inside hits the triangle", "[triangle]") {
    Triangle triangle(a, b, c, red);
    const Shape& shape = triangle;
    Ray ray(Vector(0.5, 0.5, 1), Vector(0, 0, 1));

    std::optional<HitInfo> hit = shape.intersect(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(4, tolerance));
    requireVectorsEqual(hit->point, Vector(0.5, 0.5, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    REQUIRE(&hit->material == red.get());
}

// n . D = 1, t = -4.
TEST_CASE("a triangle behind the ray is not hit", "[triangle]") {
    Triangle triangle(a, b, c, red);
    Ray ray(Vector(0.5, 0.5, 1), Vector(0, 0, -1));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}

// n . D = 0.
TEST_CASE("a ray parallel to the triangle misses it", "[triangle]") {
    Triangle triangle(a, b, c, red);
    Ray ray(Vector(0.5, 0.5, 1), Vector(1, 0, 0));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}
