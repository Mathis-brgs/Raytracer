#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "math/vector.hpp"
#include "test_helpers.hpp"

TEST_CASE("a + b adds each component", "[vector]") {
    requireVectorsEqual(Vector(3, 4, 0) + Vector(4, -3, 0), Vector(7, 1, 0));
    requireVectorsEqual(Vector(1, 2, 3) + Vector(4, 5, 6), Vector(5, 7, 9));
}

TEST_CASE("a - b subtracts each component", "[vector]") {
    requireVectorsEqual(Vector(-1, 4, 0) - Vector(-5, 2, 1), Vector(4, 2, -1));
    requireVectorsEqual(Vector(4, 5, 6) - Vector(1, 1, 2), Vector(3, 4, 4));
}

TEST_CASE("t * v scales each component", "[vector]") {
    requireVectorsEqual(2.0 * Vector(3, 4, 0), Vector(6, 8, 0));
    requireVectorsEqual(2.0 * Vector(3, -4, 1), Vector(6, -8, 2));
}

TEST_CASE("v * t scales each component", "[vector]") {
    requireVectorsEqual(Vector(3, 4, 0) * 2.0, Vector(6, 8, 0));
    requireVectorsEqual(Vector(3, -4, 1) * 2.0, Vector(6, -8, 2));
}

TEST_CASE("O + t * D gives the point on the ray at t", "[vector]") {
    Vector O(0, 8, 0);
    Vector D(3, -4, 0);
    double t = 2;

    requireVectorsEqual(O + t * D, Vector(6, 0, 0));
}

TEST_CASE("dot multiplies in pairs, then adds", "[vector]") {
    REQUIRE(Vector(3, 4, 0).dot(Vector(4, 3, 0)) == 24);
    REQUIRE(Vector(3, 4, 0).dot(Vector(4, -3, 0)) == 0);
    REQUIRE(Vector(3, 4, 12).dot(Vector(4, 3, 1)) == 36);
}

// a x b = (a.y b.z - a.z b.y, a.z b.x - a.x b.z, a.x b.y - a.y b.x).
// The result is at right angles to a and to b.
TEST_CASE("cross gives the vector at right angles to both", "[vector]") {
    requireVectorsEqual(Vector(1, 0, 0).cross(Vector(0, 1, 0)), Vector(0, 0, 1));
    // The order matters: swapping a and b flips the result.
    requireVectorsEqual(Vector(0, 1, 0).cross(Vector(1, 0, 0)), Vector(0, 0, -1));
    // No zeros, so no coordinate can hide a mistake: (2*6 - 3*5, 3*4 - 1*6, 1*5 - 2*4).
    requireVectorsEqual(Vector(1, 2, 3).cross(Vector(4, 5, 6)), Vector(-3, 6, -3));
}

TEST_CASE("length follows Pythagoras", "[vector]") {
    REQUIRE(Vector(3, -4, 0).length() == 5);
    REQUIRE(Vector(3, 4, 12).length() == 13);
}

// The course's example: length 5, so each coordinate is divided by 5.
TEST_CASE("(3, 4, 0) normalised is (3/5, 4/5, 0)", "[vector]") {
    requireVectorsEqual(Vector(3, 4, 0).normalised(), Vector(3.0 / 5, 4.0 / 5, 0));
}

TEST_CASE("normalised keeps the direction and gives length 1", "[vector]") {
    requireVectorsEqual(Vector(3, -4, 0).normalised(), Vector(0.6, -0.8, 0));
    REQUIRE_THAT(Vector(3, 4, 12).normalised().length(), WithinAbs(1, tolerance));
}
