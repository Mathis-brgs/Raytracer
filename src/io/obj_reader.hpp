#pragma once

#include <array>
#include <istream>
#include <vector>

#include "math/vector.hpp"

// Reads the triangles of an OBJ model, following RFC part 01.
// Only v (a corner) and f (a face) lines count. vt, vn, mtllib, usemtl, o, s and comments are ignored:
// the normal comes from the triangle and the material from the scene.
// A face of 4 corners is cut into 2 triangles: corners 1-2-3 and 1-3-4.
// Throws std::runtime_error on a face of another size or a face that uses a missing corner.
std::vector<std::array<Vector, 3>> readObj(std::istream& in);
