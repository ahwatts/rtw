#include "Material.h"

#include <cmath>

#include "Hittable.h"
#include "Ray.h"
#include "Texture.h"

Vector3 Material::emitted(double u, double v, const Vector3 &p) const {
    return Vector3{0, 0, 0};
}

bool Material::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const {
    return false;
}

Lambertian::Lambertian(const Vector3 &albedo)
: m_albedo{std::make_shared<SolidColor>(albedo)}
{}

Lambertian::Lambertian(std::shared_ptr<Texture> tex)
: m_albedo{tex}
{}

bool Lambertian::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const
{
    Vector3 scatter_dir = rec.normal + Vector3::randomUnit();

    if (scatter_dir.nearZero()) {
        scatter_dir = rec.normal;
    }

    scattered = Ray{rec.p, scatter_dir, in.time()};
    attenuation = m_albedo->value(rec.u, rec.v, rec.p);
    return true;
}

Metal::Metal(const Vector3 &albedo, double fuzz)
: m_albedo{albedo},
  m_fuzz{fuzz < 1 ? fuzz : 1}
{}

bool Metal::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const {
    Vector3 reflected = in.direction().reflect(rec.normal);
    reflected = reflected.normalized() + (m_fuzz * Vector3::randomUnit());
    scattered = Ray{rec.p, reflected, in.time()};
    attenuation = m_albedo;
    return reflected.dot(rec.normal) > 0;
}

Dielectric::Dielectric(double eta)
: m_eta{eta}
{}

bool Dielectric::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const {
    double eta = rec.front_face ? (1.0 / m_eta) : m_eta;
    Vector3 unitIn = in.direction().normalized();

    double cosTheta = std::fmin(dot(-unitIn, rec.normal), 1.0);
    double sinTheta = std::sqrt(1.0 - cosTheta*cosTheta);

    Vector3 scatterDir;
    if (eta*sinTheta > 1.0 || reflectance(cosTheta, eta) > randomDouble()) {
        // Total internal reflection.
        scatterDir = unitIn.reflect(rec.normal);
    } else {
        // Refraction.
        scatterDir = unitIn.refract(rec.normal, eta);
    }

    attenuation = Vector3{1.0, 1.0, 1.0};
    scattered = Ray{rec.p, scatterDir, in.time()};
    return true;
}

double Dielectric::reflectance(double cosine, double eta) {
    // Shick's approximation.
    double r0 = (1.0 - eta) / (1.0 + eta);
    r0 = r0*r0;
    return r0 + (1-r0)*std::pow(1 - cosine, 5);
}

DiffuseLight::DiffuseLight(std::shared_ptr<Texture> tex)
: m_tex{tex}
{}

DiffuseLight::DiffuseLight(const Vector3 &emit)
: m_tex{std::make_shared<SolidColor>(emit)}
{}

Vector3 DiffuseLight::emitted(double u, double v, const Vector3 &p) const {
    return m_tex->value(u, v, p);
}

Isotropic::Isotropic(const Vector3 &albedo)
: m_tex{std::make_shared<SolidColor>(albedo)}
{}

Isotropic::Isotropic(std::shared_ptr<Texture> tex)
: m_tex{tex}
{}

bool Isotropic::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const {
    scattered = Ray{rec.p, Vector3::randomUnit(), in.time()};
    attenuation = m_tex->value(rec.u, rec.v, rec.p);
    return true;
}
