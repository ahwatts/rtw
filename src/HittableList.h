#ifndef _RTW_HITTABLE_LIST_H_
#define _RTW_HITTABLE_LIST_H_

#include <memory>
#include <vector>

#include "Hittable.h"
#include "Ray.h"

class HittableList : public Hittable {
public:
    HittableList();
    HittableList(std::shared_ptr<Hittable> object);

    void clear();
    void add(std::shared_ptr<Hittable> object);
    bool hit(const Ray &r, double ray_tmin, double ray_tmax, HitRecord &rec) const override;

    std::vector<std::shared_ptr<Hittable>> objects;
};

#endif
