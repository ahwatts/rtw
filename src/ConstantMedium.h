#ifndef _RTW_CONSTANT_MEDIUM_H_
#define _RTW_CONSTANT_MEDIUM_H_

#include "Hittable.h"

class Texture;

class ConstantMedium : public Hittable {
public:
    ConstantMedium(std::shared_ptr<Hittable> boundary, double density, std::shared_ptr<Texture> tex);
    ConstantMedium(std::shared_ptr<Hittable> boundary, double density, const Vector3 &albedo);

    virtual bool hit(const Ray &r, Interval ray_t, HitRecord &rec) const override;
    virtual const AABB& boundingBox() const override;

private:
    std::shared_ptr<Hittable> m_boundary;
    double m_neg_inv_density;
    std::shared_ptr<Material> m_phase_function;
};

#endif
