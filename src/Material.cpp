#include "Material.h"

#include "Hittable.h"
#include "Ray.h"

bool Material::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const {
    return false;
}

Lambertian::Lambertian(const Vector3 &albedo)
: m_albedo{albedo}
{}

bool Lambertian::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const
{
    Vector3 scatter_dir = rec.normal + Vector3::randomUnit();

    if (scatter_dir.nearZero()) {
        scatter_dir = rec.normal;
    }

    scattered = Ray{rec.p, scatter_dir};
    attenuation = m_albedo;
    return true;
}

Metal::Metal(const Vector3 &albedo, double fuzz)
: m_albedo{albedo},
  m_fuzz{fuzz < 1 ? fuzz : 1}
{}

bool Metal::scatter(const Ray &in, const HitRecord &rec, Vector3 &attenuation, Ray &scattered) const {
    Vector3 reflected = in.direction().reflect(rec.normal);
    reflected = reflected.normalized() + (m_fuzz * Vector3::randomUnit());
    scattered = Ray{rec.p, reflected};
    attenuation = m_albedo;
    return reflected.dot(rec.normal) > 0;
}
