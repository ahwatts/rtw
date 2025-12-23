#include "Sphere.h"

#include <cmath>

#include "Vector3.h"

Sphere::Sphere(const Vector3 &center, double radius, std::shared_ptr<Material> mat)
: m_center{center, Vector3{0, 0, 0}},
  m_radius{std::fmax(radius, 0.0)},
  m_mat{mat}
{}

Sphere::Sphere(const Vector3 &center1, const Vector3 &center2, double radius, std::shared_ptr<Material> mat)
: m_center{center1, center2 - center1},
  m_radius{std::fmax(radius, 0.0)},
  m_mat{mat}
{}

bool Sphere::hit(const Ray &r, Interval ray_t, HitRecord &rec) const {
    Vector3 current_center = m_center.at(r.time());
    Vector3 oc = current_center - r.origin();
    double a = r.direction().lengthSquared();
    double h = dot(r.direction(), oc);
    double c = oc.lengthSquared() - m_radius*m_radius;
    double discriminant = h*h - a*c;

    if (discriminant < 0) {
        return false;
    }

    // Find the nearest root that lies within ray_tmin and ray_tmax.
    double sqrtd = std::sqrt(discriminant);
    double root = (h - sqrtd) / a;
    if (!ray_t.surrounds(root)) {
        root = (h + sqrtd) / a;
        if (!ray_t.surrounds(root)) {
            return false;
        }
    }

    // Record the hit record and return true.
    rec.t = root;
    rec.p = r.at(rec.t);
    rec.set_face_normal(r, (rec.p - current_center) / m_radius);
    rec.mat = m_mat;
    return true;
}
