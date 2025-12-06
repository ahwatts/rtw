#ifndef _RTW_SPHERE_H_
#define _RTW_SPHERE_H_

#include <memory>

#include "Hittable.h"
#include "Interval.h"
#include "Vector3.h"

class Material;

class Sphere : public Hittable {
public:
    Sphere(const Vector3 &center, double radius, std::shared_ptr<Material> mat);
    bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
private:
    Vector3 m_center;
    double m_radius;
    std::shared_ptr<Material> m_mat;
};

#endif
