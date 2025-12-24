#include "Texture.h"

#include <cmath>
#include <memory>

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
