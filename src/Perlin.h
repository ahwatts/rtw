#ifndef _RTW_PERLIN_H_
#define _RTW_PERLIN_H_

#include <array>

#include "Vector3.h"

class Perlin {
public:
    Perlin();

    double noise(const Vector3 &p) const;
    double turbulence(const Vector3 &p, int depth) const;

private:
    static constexpr int POINT_COUNT = 256;

    static double fade(double t);
    static void generatePermutation(std::array<int, POINT_COUNT> &p);
    static void permute(std::array<int, POINT_COUNT> &p);
    static double interpolate(const Vector3 c[2][2][2], double u, double v, double w);

    std::array<Vector3, POINT_COUNT> m_randvec;
    std::array<int, POINT_COUNT> m_perm_x, m_perm_y, m_perm_z;
};

#endif
