#ifndef _RTW_SPHERE_H_
#define _RTW_SPHERE_H_

#include <memory>
#include <utility>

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
    double pdfValue(const Vector3 &origin, const Vector3 &direction) const override;
    Vector3 random(const Vector3 &origin) const override;

private:
    static std::pair<double, double> sphereUV(const Vector3 &p);

    Ray m_center;
    double m_radius;
    std::shared_ptr<Material> m_mat;
    AABB m_bbox;
};

#endif
