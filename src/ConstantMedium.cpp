#include "ConstantMedium.h"

#include "Material.h"
#include "Ray.h"

ConstantMedium::ConstantMedium(std::shared_ptr<Hittable> boundary, double density, std::shared_ptr<Texture> tex)
: m_boundary{boundary},
  m_neg_inv_density{-1 / density},
  m_phase_function{std::make_shared<Isotropic>(tex)}
{}

ConstantMedium::ConstantMedium(std::shared_ptr<Hittable> boundary, double density, const Vector3 &albedo)
: m_boundary{boundary},
  m_neg_inv_density{-1 / density},
  m_phase_function{std::make_shared<Isotropic>(albedo)}
{}

bool ConstantMedium::hit(const Ray &r, Interval ray_t, HitRecord &rec) const {
    HitRecord rec1, rec2;

    if (!m_boundary->hit(r, Interval::universe, rec1)) {
        return false;
    }

    if (!m_boundary->hit(r, Interval{rec1.t + 0.0001, RTW_INFINITY}, rec2)) {
        return false;
    }

    if (rec1.t < ray_t.min) { rec1.t = ray_t.min; }
    if (rec2.t > ray_t.max) { rec2.t = ray_t.max; }
    if (rec1.t >= rec2.t) { return false; }
    if (rec1.t < 0) { rec1.t = 0; }

    double ray_length = r.direction().length();
    double distance_inside_boundary = (rec2.t - rec1.t) * ray_length;
    double hit_distance = m_neg_inv_density * std::log(randomDouble());

    if (hit_distance > distance_inside_boundary) {
        return false;
    }

    rec.t = rec1.t + hit_distance / ray_length;
    rec.p = r.at(rec.t);
    rec.normal = Vector3{1, 0, 0};
    rec.front_face = true;
    rec.mat = m_phase_function;

    return true;
}

const AABB &ConstantMedium::boundingBox() const {
    return m_boundary->boundingBox();
}
