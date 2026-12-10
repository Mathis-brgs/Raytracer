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

// Each ray meets the plane z = 5 just outside one side.
TEST_CASE("a ray outside each side misses the triangle", "[triangle]") {
    Triangle triangle(a, b, c, red);

    REQUIRE_FALSE(triangle.intersect(Ray(Vector(-0.5, 0.5, 1), Vector(0, 0, 1))).has_value()); // past a-b, x < 0
    REQUIRE_FALSE(triangle.intersect(Ray(Vector(0.5, -0.5, 1), Vector(0, 0, 1))).has_value()); // past a-c, y < 0
    REQUIRE_FALSE(triangle.intersect(Ray(Vector(1.5, 1.5, 1), Vector(0, 0, 1))).has_value()); // past b-c, x + y > 2
}

// Other corner order: same triangle, normal on the other side.
TEST_CASE("a triangle with its corners the other way round is still hit", "[triangle]") {
    Triangle triangle(a, c, b, red);
    Ray ray(Vector(0.5, 0.5, 1), Vector(0, 0, 1));

    std::optional<HitInfo> hit = triangle.intersect(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(4, tolerance));
    requireVectorsEqual(hit->normal, Vector(0, 0, 1));
}

// Starts 0.00001 in front of the triangle, going towards it: t = 0.00001.
// Closer than 1e-4, so it counts as the surface it leaves. Not a hit.
TEST_CASE("a hit closer than 1e-4 is ignored by a triangle", "[triangle]") {
    Triangle triangle(a, b, c, red);
    Ray ray(Vector(0.5, 0.5, 4.99999), Vector(0, 0, 1));

    REQUIRE_FALSE(triangle.intersect(ray).has_value());
}
