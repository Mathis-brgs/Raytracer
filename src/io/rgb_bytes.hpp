#pragma once

#include <vector>

#include "image/image.hpp"

// 3 bytes per pixel (red, green, blue), row after row from the top left.
// Each channel is clamped to [0, 1], then scaled to 0..255 and floored (RFC part 02).
std::vector<unsigned char> rgbBytes(const Image& image);
