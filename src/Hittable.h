#ifndef _RTW_HITTABLE_H_
#define _RTW_HITTABLE_H_

#include <memory>

#include "Interval.h"
#include "Vector3.h"

class AABB;
class Material;
class Ray;

class HitRecord {
public:
    Vector3 p;
    Vector3 normal;
    std::shared_ptr<Material> mat;
    double t;
    double u, v;
    bool front_face;

    void set_face_normal(const Ray &r, const Vector3 &outward_normal);
};

class Hittable {
public:
    virtual ~Hittable() = default;
    virtual bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const = 0;
    virtual const AABB& boundingBox() const = 0;
};

#endif
