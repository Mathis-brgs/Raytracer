#include "io/rgb_bytes.hpp"

#include <algorithm>
#include <cmath>

// floor, not round: the rule of RFC part 02, so every group gives the same bytes.
static unsigned char toByte(double channel) {
    return static_cast<unsigned char>(std::floor(std::clamp(channel, 0.0, 1.0) * 255));
}

std::vector<unsigned char> rgbBytes(const Image& image) {
    std::vector<unsigned char> bytes;
    bytes.reserve(image.width() * image.height() * 3);
    for (unsigned int y = 0; y < image.height(); y++) {
        for (unsigned int x = 0; x < image.width(); x++) {
            Colour colour = image.pixel(x, y);
            bytes.push_back(toByte(colour.r()));
            bytes.push_back(toByte(colour.g()));
            bytes.push_back(toByte(colour.b()));
        }
    }
    return bytes;
}
