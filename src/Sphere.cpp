#include "Sphere.h"

#include <cmath>
#include <memory>
#include <numbers>
#include <utility>

#include "AABB.h"
#include "ONB.h"
#include "Vector3.h"

Sphere::Sphere(const Vector3 &center, double radius, std::shared_ptr<Material> mat)
: m_center{center, Vector3{0, 0, 0}},
  m_radius{std::fmax(radius, 0.0)},
  m_mat{mat},
  m_bbox{}
{
    Vector3 rvec = Vector3{radius, radius, radius};
    m_bbox = AABB{center - rvec, center + rvec};
}

Sphere::Sphere(const Vector3 &center1, const Vector3 &center2, double radius, std::shared_ptr<Material> mat)
: m_center{center1, center2 - center1},
  m_radius{std::fmax(radius, 0.0)},
  m_mat{mat},
  m_bbox{}
{
    Vector3 rvec = Vector3{radius, radius, radius};
    AABB box1{m_center.at(0) - rvec, m_center.at(0) + rvec};
    AABB box2{m_center.at(1) - rvec, m_center.at(1) + rvec};
    m_bbox = AABB{box1, box2};
}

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
    Vector3 outward_normal = (rec.p - current_center) / m_radius;
    rec.set_face_normal(r, outward_normal);
    auto uv = sphereUV(outward_normal);
    rec.u = uv.first;
    rec.v = uv.second;
    rec.mat = m_mat;
    return true;
}

const AABB& Sphere::boundingBox() const {
    return m_bbox;
}

double Sphere::pdfValue(const Vector3 &origin, const Vector3 &direction) const {
    HitRecord rec;
    if (!hit(Ray{origin, direction}, Interval{0.0001, RTW_INFINITY}, rec)) {
        return 0.0;
    }

    double dist_squared = (m_center.at(0) - origin).lengthSquared();
    double cos_theta_max = std::sqrt(1 - m_radius*m_radius*dist_squared);
    double solid_angle = 2 * std::numbers::pi * (1 - cos_theta_max);
    return 1 / solid_angle;
}

Vector3 Sphere::random(const Vector3 &origin) const {
    Vector3 direction = m_center.at(0) - origin;
    double dist_squared = direction.lengthSquared();
    ONB uvw{direction};
    return uvw.transform(Vector3::randomToSphere(m_radius, dist_squared));
}

std::pair<double, double> Sphere::sphereUV(const Vector3 &p) {
    static double pi = std::numbers::pi;
    double theta = std::acos(-p.y);
    double phi = std::atan2(-p.z, p.x) + pi;
    return std::pair<double, double>{phi / (2*pi), theta / pi};
}
