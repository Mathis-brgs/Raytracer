#include <catch2/catch_test_macros.hpp>

#include <array>
#include <sstream>
#include <vector>

#include "io/obj_reader.hpp"
#include "test_helpers.hpp"

static void requireTriangleEqual(const std::array<Vector, 3>& actual, const Vector& a, const Vector& b, const Vector& c) {
    requireVectorsEqual(actual[0], a);
    requireVectorsEqual(actual[1], b);
    requireVectorsEqual(actual[2], c);
}

// Corners are counted from 1: "f 1 2 3" uses the first three v lines.
TEST_CASE("readObj: a face of 3 corners gives one triangle", "[obj]") {
    std::istringstream obj("v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n");

    std::vector<std::array<Vector, 3>> triangles = readObj(obj);

    REQUIRE(triangles.size() == 1);
    requireTriangleEqual(triangles[0], Vector(0, 0, 0), Vector(1, 0, 0), Vector(0, 1, 0));
}

// As the client's models are written: v/vt/vn corners and lines we do not use. Only the v number counts.
TEST_CASE("readObj: texture, normal and material lines are ignored", "[obj]") {
    std::istringstream obj(
        "# Blender 4.3.0\n"
        "mtllib cube.mtl\n"
        "o Cube\n"
        "v 0 0 0\nv 1 0 0\nv 0 1 0\n"
        "vn 0 0 1\n"
        "vt 0.5 0.5\n"
        "s 0\n"
        "usemtl Material\n"
        "f 3/1/1 1/1/1 2/1/1\n");

    std::vector<std::array<Vector, 3>> triangles = readObj(obj);

    REQUIRE(triangles.size() == 1);
    requireTriangleEqual(triangles[0], Vector(0, 1, 0), Vector(0, 0, 0), Vector(1, 0, 0));
}

// A square, corners 1 2 3 4, is cut into 1-2-3 and 1-3-4.
TEST_CASE("readObj: a face of 4 corners gives two triangles", "[obj]") {
    std::istringstream obj("v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\nf 1 2 3 4\n");

    std::vector<std::array<Vector, 3>> triangles = readObj(obj);

    REQUIRE(triangles.size() == 2);
    requireTriangleEqual(triangles[0], Vector(0, 0, 0), Vector(1, 0, 0), Vector(1, 1, 0));
    requireTriangleEqual(triangles[1], Vector(0, 0, 0), Vector(1, 1, 0), Vector(0, 1, 0));
}

TEST_CASE("readObj: a face of 5 corners is refused", "[obj]") {
    std::istringstream obj("v 0 0 0\nv 1 0 0\nv 1 1 0\nv 0 1 0\nv 0 2 0\nf 1 2 3 4 5\n");

    REQUIRE_THROWS(readObj(obj));
}

TEST_CASE("readObj: a face that uses a missing corner is refused", "[obj]") {
    std::istringstream obj("v 0 0 0\nv 1 0 0\nf 1 2 3\n");

    REQUIRE_THROWS(readObj(obj));
}
