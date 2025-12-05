#include <cmath>

#include "Sphere.h"
#include "Vector3.h"
#include "Hittable.h"
#include "Ray.h"

Sphere::Sphere(const Vector3 &center, double radius)
: m_center{center},
  m_radius{std::fmax(radius, 0.0)}
{}

bool Sphere::hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &rec) const {
    Vector3 oc = m_center - r.origin();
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
    if (root <= ray_tmin || root >= ray_tmax) {
        root = (h + sqrtd) / a;
        if (root <= ray_tmin || root >= ray_tmax) {
            return false;
        }
    }

    // Record the hit record and return true.
    rec.t = root;
    rec.p = r.at(rec.t);
    rec.set_face_normal(r, (rec.p - m_center) / m_radius);
    return true;
}
