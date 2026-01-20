#ifndef _RTW_HITTABLE_LIST_H_
#define _RTW_HITTABLE_LIST_H_

#include <memory>
#include <vector>

#include "AABB.h"
#include "Hittable.h"
#include "Interval.h"

class Ray;

class HittableList : public Hittable {
public:
    HittableList();
    HittableList(std::shared_ptr<Hittable> object);

    void clear();
    void add(std::shared_ptr<Hittable> object);
    bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
    const AABB& boundingBox() const override;
    double pdfValue(const Vector3 &origin, const Vector3 &direction) const override;
    Vector3 random(const Vector3 &origin) const override;
    bool empty() const override;

    std::vector<std::shared_ptr<Hittable>> objects;

private:
    AABB m_bbox;
};

#endif
