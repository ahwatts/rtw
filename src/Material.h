#ifndef _RTW_MATERIAL_H_
#define _RTW_MATERIAL_H_

#include "Texture.h"
#include "Vector3.h"

class HitRecord;
class Ray;

class Material {
public:
    virtual ~Material() = default;
    virtual Vector3 emitted(const Ray &in, const HitRecord &rec, double u, double v, const Vector3 &p) const;
    virtual bool scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered, double &pdf) const;
    virtual double scatteringPdf(const Ray &in, const HitRecord &rec, const Ray &scattered) const;
};

class Lambertian : public Material {
public:
    Lambertian(const Vector3 &albedo);
    Lambertian(std::shared_ptr<Texture> tex);
    bool scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered, double &pdf) const override;
    double scatteringPdf(const Ray &in, const HitRecord &rec, const Ray &scattered) const override;
private:
    std::shared_ptr<Texture> m_albedo;
};

class Metal : public Material {
public:
    Metal(const Vector3 &albedo, double fuzz);
    bool scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered, double &pdf) const override;
private:
    Vector3 m_albedo;
    double m_fuzz;
};

class Dielectric : public Material {
public:
    Dielectric(double eta);
    bool scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered, double &pdf) const override;
private:
    double m_eta;

    static double reflectance(double cosine, double eta);
};

class DiffuseLight : public Material {
public:
    DiffuseLight(std::shared_ptr<Texture> tex);
    DiffuseLight(const Vector3 &emit);

    Vector3 emitted(const Ray &in, const HitRecord &rec, double u, double v, const Vector3 &p) const override;

private:
    std::shared_ptr<Texture> m_tex;
};

class Isotropic : public Material {
public:
    Isotropic(const Vector3 &albedo);
    Isotropic(std::shared_ptr<Texture> tex);

    bool scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered, double &pdf) const override;
    double scatteringPdf(const Ray &in, const HitRecord &rec, const Ray &scattered) const override;

private:
    std::shared_ptr<Texture> m_tex;
};

#endif
