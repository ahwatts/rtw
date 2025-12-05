#ifndef _RTW_HITTABLE_H_
#define _RTW_HITTABLE_H_

#include "Vector3.h"

class Ray;

class HitRecord {
public:
    Vector3 p;
    Vector3 normal;
    double t;
    bool front_face;

    void set_face_normal(const Ray &r, const Vector3 &outward_normal);
};

class Hittable {
public:
    virtual ~Hittable() = default;
    virtual bool hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &rec) const = 0;
};

#endif
