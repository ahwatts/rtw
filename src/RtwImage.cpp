#include "RtwImage.h"

#include <print>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

RtwImage::RtwImage()
: m_pixel_data{},
  m_image_width{0},
  m_image_height{0},
  m_comps_per_scanline{0}
{}

RtwImage::RtwImage(const std::string &filename)
: RtwImage{}
{
    if (load(filename)) return;
    if (load("images/" + filename)) return;
    if (load("../images/" + filename)) return;
    if (load("../../images/" + filename)) return;

    std::println(stderr, "Unable to find image file {}", filename);
}

bool RtwImage::load(const std::string &filename) {
    int _components;
    float *fdata = stbi_loadf(
        filename.c_str(),
        &m_image_width, &m_image_height, &_components,
        COMPS_PER_PIXEL
    );

    if (fdata == nullptr) return false;
    m_comps_per_scanline = m_image_width * COMPS_PER_PIXEL;
    int num_floats = m_image_width * m_image_height * COMPS_PER_PIXEL;
    m_pixel_data.resize(num_floats);
    m_pixel_data.assign(fdata, fdata + num_floats);
    stbi_image_free(fdata);
    return true;
}

std::optional<RtwImage::Pixel> RtwImage::pixelData(int x, int y) const {
    if (m_pixel_data.empty()) {
        return std::optional<Pixel>();
    } else {
        int offset = (y * m_comps_per_scanline) + (x * COMPS_PER_PIXEL);
        std::optional<Pixel> p{Pixel{m_pixel_data.cbegin() + offset, COMPS_PER_PIXEL}};
        // std::println(stderr, "({}, {}) -> {}", x, y, p.value());
        return p;
    }
}
