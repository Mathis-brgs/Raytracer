#include "io/jpeg_saver.hpp"

#include <stdexcept>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "io/rgb_bytes.hpp"

// 1 to 100. Higher is closer to the image, and a bigger file.
const int quality = 95;

void JpegSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes = rgbBytes(image);

    // Returns 0 on failure.
    if (stbi_write_jpg(path.c_str(), image.width(), image.height(), 3, bytes.data(), quality) == 0) {
        throw std::runtime_error("Could not save JPEG to " + path);
    }
}
