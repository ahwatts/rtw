#include "Texture.h"

#include <cmath>
#include <memory>
#include <string>

#include "Vector3.h"

SolidColor::SolidColor(const Vector3 &albedo)
: m_albedo{albedo}
{}

SolidColor::SolidColor(double red, double green, double blue)
: m_albedo{red, green, blue}
{}

Vector3 SolidColor::value(double u, double v, const Vector3 &p) const {
    return m_albedo;
}

Checkerboard::Checkerboard(double scale, std::shared_ptr<Texture> even, std::shared_ptr<Texture> odd)
: m_inv_scale{1.0 / scale},
  m_even{even},
  m_odd{odd}
{}

Checkerboard::Checkerboard(double scale, const Vector3 &c1, const Vector3 &c2)
: m_inv_scale{1.0 / scale},
  m_even{std::make_shared<SolidColor>(c1)},
  m_odd{std::make_shared<SolidColor>(c2)}
{}

Vector3 Checkerboard::value(double u, double v, const Vector3 &p) const {
    int xi = static_cast<int>(std::floor(m_inv_scale * p.x));
    int yi = static_cast<int>(std::floor(m_inv_scale * p.y));
    int zi = static_cast<int>(std::floor(m_inv_scale * p.z));

    bool is_even = (xi + yi + zi) % 2 == 0;
    return is_even ? m_even->value(u, v, p) : m_odd->value(u, v, p);
}

ImageTexture::ImageTexture(const std::string &filename)
: m_image{filename}
{}

Vector3 ImageTexture::value(double u, double v, const Vector3 &p) const {
    // If there's no image data, return cyan as a debug tool.
    if (m_image.height() == 0) return Vector3{0, 1, 1};

    u = Interval{0, 1}.clamp(u);
    v = 1.0 - Interval{0, 1}.clamp(v); // Flip v to image coordinates.

    int i = static_cast<int>(u * m_image.width());
    int j = static_cast<int>(v * m_image.height());
    auto opt_pixel = m_image.pixelData(i, j).value();

    return Vector3{opt_pixel[0], opt_pixel[1], opt_pixel[2]};
}

NoiseTexture::NoiseTexture(double scale)
: m_noise{},
  m_scale{scale}
{}

Vector3 NoiseTexture::value(double u, double v, const Vector3 &p) const {
    // return Vector3{1, 1, 1} * 0.5 * (1 + m_noise.noise(m_scale * p));
    // return Vector3{1, 1, 1} * m_noise.turbulence(p, 7);
    return Vector3{0.5, 0.5, 0.5} * (1 + std::sin(m_scale * p.z + 10 * m_noise.turbulence(p, 7)));
}
