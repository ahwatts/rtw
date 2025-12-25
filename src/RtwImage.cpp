#include "RtwImage.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

RtwImage::RtwImage()
{}

RtwImage::RtwImage(std::string &filename)
{}

bool RtwImage::load(const std::string &filename) {
    return false;
}

const unsigned char *RtwImage::pixelData(int x, int y) const {
    return nullptr;
}
