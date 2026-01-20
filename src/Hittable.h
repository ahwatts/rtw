#ifndef _RTW_HITTABLE_H_
#define _RTW_HITTABLE_H_

#include <memory>

#include "AABB.h"
#include "Interval.h"
#include "Vector3.h"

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
    virtual double pdfValue(const Vector3 &origin, const Vector3 &direction) const;
    virtual Vector3 random(const Vector3 &origin) const;
    virtual bool empty() const;
};

class Translate : public Hittable {
public:
    Translate(std::shared_ptr<Hittable> object, const Vector3 &offset);
    bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
    const AABB& boundingBox() const override;

private:
    std::shared_ptr<Hittable> m_object;
    Vector3 m_offset;
    AABB m_bbox;
};

class RotateY : public Hittable {
public:
    RotateY(std::shared_ptr<Hittable> object, double angle);
    bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
    const AABB& boundingBox() const override;

private:
    std::shared_ptr<Hittable> m_object;
    double m_sin_theta;
    double m_cos_theta;
    AABB m_bbox;
};

#endif
