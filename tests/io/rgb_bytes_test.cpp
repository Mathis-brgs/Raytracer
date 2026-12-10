#include <catch2/catch_test_macros.hpp>

#include <vector>

#include "io/rgb_bytes.hpp"

// Compared as ints, so that a failure prints numbers and not characters.
static std::vector<int> asInts(const std::vector<unsigned char>& bytes) {
    return std::vector<int>(bytes.begin(), bytes.end());
}

TEST_CASE("rgbBytes: 3 bytes per pixel, row after row", "[rgb]") {
    Image image(2, 2);
    image.setPixel(1, 0, Colour(0, 1, 0));
    image.setPixel(0, 1, Colour(0, 0, 1));

    std::vector<int> expected = {0, 0, 0, 0, 255, 0, 0, 0, 255, 0, 0, 0};
    REQUIRE(asInts(rgbBytes(image)) == expected);
}

TEST_CASE("rgbBytes: channels outside [0, 1] are clamped", "[rgb]") {
    Image image(1, 1);
    image.setPixel(0, 0, Colour(2, -1, 1));

    std::vector<int> expected = {255, 0, 255};
    REQUIRE(asInts(rgbBytes(image)) == expected);
}

// RFC part 02: byte = floor(clamp(c, 0, 1) x 255). 0.5 x 255 = 127.5, floored to 127.
TEST_CASE("rgbBytes: 0.5 gives 127", "[rgb]") {
    Image image(1, 1);
    image.setPixel(0, 0, Colour(1, 0.5, 0));

    std::vector<int> expected = {255, 127, 0};
    REQUIRE(asInts(rgbBytes(image)) == expected);
}

// The client's sky: 0.45 x 255 = 114.75, 0.62 x 255 = 158.1, 0.85 x 255 = 216.75.
// Floored: (114, 158, 216), the top-left pixel of the client's set.png. Rounding would give (115, 158, 217).
TEST_CASE("rgbBytes: the client's sky gives the bytes of set.png", "[rgb]") {
    Image image(1, 1);
    image.setPixel(0, 0, Colour(0.45, 0.62, 0.85));

    std::vector<int> expected = {114, 158, 216};
    REQUIRE(asInts(rgbBytes(image)) == expected);
}
