#ifndef _RTW_QUAD_H_
#define _RTW_QUAD_H_

#include "AABB.h"
#include "Hittable.h"
#include "HittableList.h"
#include "Interval.h"
#include "Ray.h"
#include "Vector3.h"

class Material;

class Quad : public Hittable {
public:
    Quad(const Vector3 &q, const Vector3 &u, const Vector3 &v, std::shared_ptr<Material> mat);

    bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
    const AABB& boundingBox() const override;

    double pdfValue(const Vector3 &origin, const Vector3 &direction) const override;
    Vector3 random(const Vector3 &origin) const override;

private:
    virtual void setBoundingBox();
    virtual bool isInterior(double a, double b, HitRecord &rec) const;

    Vector3 m_origin, m_u_axis, m_v_axis;
    std::shared_ptr<Material> m_mat;
    AABB m_bbox;

    Vector3 m_normal;
    double m_d;
    Vector3 m_w;
    double m_area;
};

std::shared_ptr<HittableList> make_box(const Vector3 &a, const Vector3 &b, std::shared_ptr<Material> mat);

#endif
