#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <filesystem>
#include <string>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "io/jpeg_saver.hpp"

static std::string tempPath(const std::string& name) {
    return (std::filesystem::temp_directory_path() / name).string();
}

TEST_CASE("a saved JPEG can be read back, with the image's size", "[jpeg]") {
    std::string path = tempPath("jpeg_saver_size_test.jpg");
    JpegSaver().save(Image(3, 2), path);

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* bytes = stbi_load(path.c_str(), &width, &height, &channels, 3);

    REQUIRE(bytes != nullptr);
    REQUIRE(width == 3);
    REQUIRE(height == 2);

    stbi_image_free(bytes);
    std::filesystem::remove(path);
}

// Orange (1, 0.5, 0) is (255, 127, 0). JPEG is lossy: each byte may be a few steps off.
TEST_CASE("a saved JPEG keeps the colour, within a few steps", "[jpeg]") {
    std::string path = tempPath("jpeg_saver_colour_test.jpg");
    Image image(8, 8);
    for (unsigned int y = 0; y < 8; y++) {
        for (unsigned int x = 0; x < 8; x++) {
            image.setPixel(x, y, Colour(1, 0.5, 0));
        }
    }
    JpegSaver().save(image, path);

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* bytes = stbi_load(path.c_str(), &width, &height, &channels, 3);
    REQUIRE(bytes != nullptr);

    const int margin = 8;
    REQUIRE(std::abs(bytes[0] - 255) <= margin);
    REQUIRE(std::abs(bytes[1] - 127) <= margin);
    REQUIRE(std::abs(bytes[2] - 0) <= margin);

    stbi_image_free(bytes);
    std::filesystem::remove(path);
}

TEST_CASE("saving a JPEG to a folder that does not exist throws", "[jpeg]") {
    REQUIRE_THROWS(JpegSaver().save(Image(1, 1), "/no/such/folder/out.jpg"));
}
