#include "Material.h"

#include <cmath>
#include <numbers>

#include "Hittable.h"
#include "ONB.h"
#include "PDF.h"
#include "Ray.h"
#include "Texture.h"

Vector3 Material::emitted(const Ray &in, const HitRecord &rec, double u, double v, const Vector3 &p) const {
    return Vector3{0, 0, 0};
}

bool Material::scatter(const Ray &in, const HitRecord &rec, ScatterRecord &srec) const {
    return false;
}

double Material::scatteringPdf(const Ray &in, const HitRecord &rec, const Ray &scattered) const {
    return 0.0;
}

Lambertian::Lambertian(const Vector3 &albedo)
: m_albedo{std::make_shared<SolidColor>(albedo)}
{}

Lambertian::Lambertian(std::shared_ptr<Texture> tex)
: m_albedo{tex}
{}

bool Lambertian::scatter(const Ray &in, const HitRecord &rec, ScatterRecord &srec) const {
    srec.attenuation = m_albedo->value(rec.u, rec.v, rec.p);
    srec.skip_pdf = false;
    srec.pdf = std::make_shared<CosinePDF>(rec.normal);
    return true;
}

double Lambertian::scatteringPdf(const Ray &in, const HitRecord &rec, const Ray &scattered) const {
    double cos_theta = rec.normal.dot(scattered.direction().normalized());
    return cos_theta < 0 ? 0 : (cos_theta / std::numbers::pi);
}

Metal::Metal(const Vector3 &albedo, double fuzz)
: m_albedo{albedo},
  m_fuzz{fuzz < 1 ? fuzz : 1}
{}

bool Metal::scatter(const Ray &in, const HitRecord &rec, ScatterRecord &srec) const {
    Vector3 reflected = in.direction().reflect(rec.normal);
    reflected = reflected.normalized() + (m_fuzz * Vector3::randomUnit());
    srec.attenuation = m_albedo;
    srec.skip_pdf = true;
    srec.pdf = nullptr;
    srec.skip_pdf_ray = Ray{rec.p, reflected, in.time()};
    return reflected.dot(rec.normal) > 0;
}

Dielectric::Dielectric(double eta)
: m_eta{eta}
{}

bool Dielectric::scatter(const Ray &in, const HitRecord &rec, ScatterRecord &srec) const {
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

    srec.attenuation = Vector3{1.0, 1.0, 1.0};
    srec.skip_pdf = true;
    srec.pdf = nullptr;
    srec.skip_pdf_ray = Ray{rec.p, scatterDir, in.time()};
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

Vector3 DiffuseLight::emitted(const Ray &in, const HitRecord &rec, double u, double v, const Vector3 &p) const {
    if (rec.front_face) {
        return m_tex->value(u, v, p);
    } else {
        return Vector3{0, 0, 0};
    }
}

Isotropic::Isotropic(const Vector3 &albedo)
: m_tex{std::make_shared<SolidColor>(albedo)}
{}

Isotropic::Isotropic(std::shared_ptr<Texture> tex)
: m_tex{tex}
{}

bool Isotropic::scatter(const Ray &in, const HitRecord &rec, ScatterRecord &srec) const {
    srec.attenuation = m_tex->value(rec.u, rec.v, rec.p);
    srec.skip_pdf = false;
    srec.pdf = std::make_shared<SpherePDF>();
    return true;
}

double Isotropic::scatteringPdf(const Ray &in, const HitRecord &rec, const Ray &scattered) const {
    return 1.0 / (4*std::numbers::pi);
}
