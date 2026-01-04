#ifndef _RTW_TEXTURE_H_
#define _RTW_TEXTURE_H_

#include <memory>
#include <string>

#include "Perlin.h"
#include "RtwImage.h"
#include "Vector3.h"

class Texture {
public:
    virtual ~Texture() = default;
    virtual Vector3 value(double u, double v, const Vector3 &p) const = 0;
};

class SolidColor : public Texture {
public:
    SolidColor(const Vector3 &albedo);
    SolidColor(double red, double green, double blue);

    Vector3 value(double u, double v, const Vector3 &p) const override;

private:
    Vector3 m_albedo;
};

class Checkerboard : public Texture {
public:
    Checkerboard(double scale, std::shared_ptr<Texture> even, std::shared_ptr<Texture> odd);
    Checkerboard(double scale, const Vector3 &c1, const Vector3 &c2);

    Vector3 value(double u, double v, const Vector3 &p) const override;

private:
    double m_inv_scale;
    std::shared_ptr<Texture> m_even;
    std::shared_ptr<Texture> m_odd;
};

class ImageTexture : public Texture {
public:
    ImageTexture(const std::string &filename);

    Vector3 value(double u, double v, const Vector3 &p) const override;

private:
    RtwImage m_image;
};

class NoiseTexture : public Texture {
public:
    NoiseTexture(double scale);

    Vector3 value(double u, double v, const Vector3 &p) const override;

private:
    Perlin m_noise;
    double m_scale;
};

#endif
