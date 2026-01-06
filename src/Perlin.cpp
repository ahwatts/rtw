#include "Perlin.h"

#include "Vector3.h"

Perlin::Perlin() {
    for (auto &f : m_randvec) {
        f = Vector3::randomUnit();
    }

    generatePermutation(m_perm_x);
    generatePermutation(m_perm_y);
    generatePermutation(m_perm_z);
}

double Perlin::noise(const Vector3 &p) const {
    double u = p.x - std::floor(p.x);
    double v = p.y - std::floor(p.y);
    double w = p.z - std::floor(p.z);

    int i = static_cast<int>(std::floor(p.x));
    int j = static_cast<int>(std::floor(p.y));
    int k = static_cast<int>(std::floor(p.z));
    Vector3 c[2][2][2];

    for (int di = 0; di < 2; ++di) {
        for (int dj = 0; dj < 2; ++dj) {
            for (int dk = 0; dk < 2; ++dk) {
                c[di][dj][dk] = m_randvec[
                    m_perm_x[(i+di) & 255] ^
                    m_perm_y[(j+dj) & 255] ^
                    m_perm_z[(k+dk) & 255]
                ];
            }
        }
    }

    return interpolate(c, u, v, w);
}

double Perlin::turbulence(const Vector3 &p, int depth) const {
    double accum = 0;
    Vector3 temp = p;
    double weight = 1;

    for (int i = 0; i < depth; ++i) {
        accum += weight * noise(temp);
        weight *= 0.5;
        temp *= 2;
    }

    return std::fabs(accum);
}

double Perlin::fade(double t) {
    return t*t*(3-2*t);
}

void Perlin::generatePermutation(std::array<int, POINT_COUNT> &p) {
    for (int i = 0; i < p.size(); ++i) {
        p[i] = i;
    }

    permute(p);
}

void Perlin::permute(std::array<int, POINT_COUNT> &p) {
    for (int i = p.size() - 1; i >= 0; --i) {
        int target = randomInt(0, i);
        std::swap(p[i], p[target]);
    }
}

double Perlin::interpolate(const Vector3 c[2][2][2], double u, double v, double w) {
    double uu = fade(u);
    double vv = fade(v);
    double ww = fade(w);
    double accum = 0;

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                Vector3 weight_v{u-i, v-j, w-k};
                accum += (i*uu + (1-i)*(1-uu))
                       * (j*vv + (1-j)*(1-vv))
                       * (k*ww + (1-k)*(1-ww))
                       * c[i][j][k].dot(weight_v);
            }
        }
    }

    return accum;
}
