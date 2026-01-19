#ifndef _RTW_PDF_H_
#define _RTW_PDF_H_

#include <memory>

#include "ONB.h"
#include "Vector3.h"

class Hittable;

class PDF {
public:
    virtual ~PDF() = default;

    virtual double value(const Vector3 &direction) const = 0;
    virtual Vector3 generate() const = 0;
};

class SpherePDF : public PDF {
public:
    double value(const Vector3 &direction) const override;
    Vector3 generate() const override;
};

class CosinePDF : public PDF {
public:
    CosinePDF(const Vector3 &w);

    double value(const Vector3 &direction) const override;
    Vector3 generate() const override;

private:
    ONB m_uvw;
};

class HittablePDF : public PDF {
public:
    HittablePDF(const Hittable &objects, const Vector3 &origin);

    double value(const Vector3 &direction) const override;
    Vector3 generate() const override;

private:
    const Hittable &m_objects;
    Vector3 m_origin;
};

class MixturePDF : public PDF {
public:
    MixturePDF(std::shared_ptr<PDF> p1, std::shared_ptr<PDF> p2);

    double value(const Vector3 &direction) const override;
    Vector3 generate() const override;

private:
    std::shared_ptr<PDF> m_pdfs[2];
};

#endif
