#pragma once

#include <string>

#include "io/image_saver.hpp"

// Saves an image as a JPEG file, RGB. JPEG loses a little detail.
class JpegSaver : public ImageSaver {
public:
    void save(const Image& image, const std::string& path) const override;
};
