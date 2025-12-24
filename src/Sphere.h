#ifndef _RTW_SPHERE_H_
#define _RTW_SPHERE_H_

#include <memory>

#include "AABB.h"
#include "Hittable.h"
#include "Interval.h"
#include "Ray.h"

class Material;

class Sphere : public Hittable {
public:
    Sphere(const Vector3 &center, double radius, std::shared_ptr<Material> mat);
    Sphere(const Vector3 &center1, const Vector3 &center2, double radius, std::shared_ptr<Material> mat);
    bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
    const AABB& boundingBox() const override;
    
private:
    Ray m_center;
    double m_radius;
    std::shared_ptr<Material> m_mat;
    AABB m_bbox;
};

#endif
