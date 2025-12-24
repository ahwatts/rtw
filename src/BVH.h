#ifndef _RTW_BVH_H_
#define _RTW_BVH_H_

#include <memory>
#include <vector>

#include "AABB.h"
#include "Hittable.h"
#include "HittableList.h"
#include "Interval.h"

class Hittable;

class BVHNode : public Hittable {
public:
    BVHNode(HittableList list);
    BVHNode(std::vector<std::shared_ptr<Hittable>> &objects, size_t start, size_t end);

    bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
    const AABB& boundingBox() const override;

private:
    static bool boxCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b, int axis);
    static bool boxXCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b);
    static bool boxYCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b);
    static bool boxZCompare(const std::shared_ptr<Hittable> a, const std::shared_ptr<Hittable> b);

    std::shared_ptr<Hittable> m_left;
    std::shared_ptr<Hittable> m_right;
    AABB m_bbox;
};

#endif
