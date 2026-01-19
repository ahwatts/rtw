#include "PDF.h"

#include "Hittable.h"

#include <numbers>

double SpherePDF::value(const Vector3 &direction) const {
    return 1.0 / (4.0 * std::numbers::pi);
}

Vector3 SpherePDF::generate() const {
    return Vector3::randomUnit();
}

CosinePDF::CosinePDF(const Vector3 &w)
: m_uvw{w}
{}

double CosinePDF::value(const Vector3 &direction) const {
    double cos_theta = direction.normalized().dot(m_uvw.w());
    return std::max(0.0, cos_theta / std::numbers::pi);
}

Vector3 CosinePDF::generate() const {
    return m_uvw.transform(Vector3::randomCosineDirection());
}

HittablePDF::HittablePDF(const Hittable &objects, const Vector3 &origin)
: m_objects{objects},
  m_origin{origin}
{}

double HittablePDF::value(const Vector3 &direction) const {
    return m_objects.pdfValue(m_origin, direction);
}

Vector3 HittablePDF::generate() const {
    return m_objects.random(m_origin);
}

MixturePDF::MixturePDF(std::shared_ptr<PDF> p1, std::shared_ptr<PDF> p2)
: m_pdfs{p1, p2}
{}

double MixturePDF::value(const Vector3 &direction) const {
    return 0.5*m_pdfs[0]->value(direction) + 0.5*m_pdfs[1]->value(direction);
}

Vector3 MixturePDF::generate() const {
    if (randomDouble() < 0.5) {
        return m_pdfs[0]->generate();
    } else {
        return m_pdfs[1]->generate();
    }
}
