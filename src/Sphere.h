#ifndef _RTW_SPHERE_H_
#define _RTW_SPHERE_H_

#include "Hittable.h"
#include "Vector3.h"

class Sphere : public Hittable {
public:
    Sphere(const Vector3 &center, double radius);
    bool hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &rec) const override;
private:
    Vector3 m_center;
    double m_radius;
};

#endif
