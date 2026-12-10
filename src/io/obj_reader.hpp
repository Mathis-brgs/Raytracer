#pragma once

#include <array>
#include <istream>
#include <vector>

#include "math/vector.hpp"

// Reads the triangles of an OBJ model, following RFC part 01.
// Only v (a corner) and f (a face) lines count. vt, vn, mtllib, usemtl, o, s and comments are ignored:
// the normal comes from the triangle and the material from the scene.
// A face of 3 or more corners is cut as a fan from its first corner: 1-2-3, 1-3-4, 1-4-5...
// Corners are numbered from 1. A negative number counts back from the last corner read: -1 is the last.
// Throws std::runtime_error on a face of fewer than 3 corners or a face that uses a missing corner.
std::vector<std::array<Vector, 3>> readObj(std::istream& in);
