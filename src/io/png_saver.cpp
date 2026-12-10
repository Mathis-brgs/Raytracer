#include "io/png_saver.hpp"

#include <stdexcept>
#include <vector>

#include "io/rgb_bytes.hpp"
#include "lodepng.h"

void PngSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes = rgbBytes(image);

    // LodePNG compresses the bytes and writes the file. It returns 0 on success.
    unsigned int error = lodepng::encode(path, bytes, image.width(), image.height(), LCT_RGB);
    if (error != 0) {
        throw std::runtime_error("Could not save PNG to " + path + ": " + lodepng_error_text(error));
    }
}
