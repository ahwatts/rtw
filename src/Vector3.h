#ifndef _RTW_VEC3_H_
#define _RTW_VEC3_H_

#include <format>

#include "Common.h"
#include "Interval.h"

class Vector3 {
public:
    Vector3();
    Vector3(double e0, double e1, double e2);

    double operator[](int i) const;
    double& operator[](int i);
    Vector3 operator-() const;
    Vector3& operator+=(const Vector3 &v);
    Vector3& operator*=(double t);
    Vector3& operator/=(double t);

    double length() const;
    double lengthSquared() const;

    double dot(const Vector3 &v) const;
    Vector3 cross(const Vector3 &v) const;
    Vector3 reflect(const Vector3 &normal) const;
    Vector3 refract(const Vector3 &normal, double eta) const;
    Vector3& normalize();
    Vector3 normalized() const;
    bool nearZero() const;

    static Vector3 random();
    static Vector3 random(double min, double max);
    static Vector3 randomUnit();
    static Vector3 randomOnHemisphere(const Vector3 &normal);
    static Vector3 randomInUnitDisk();
    static Vector3 randomCosineDirection();
    static Vector3 randomToSphere(double radius, double distance_squared);

    union {
        double e[3];
        struct {
            double x, y, z;
        };
        struct {
            double r, g, b;
        };
    };
};

Vector3 operator+(const Vector3 &v1, const Vector3 &v2);
Vector3 operator-(const Vector3 &v1, const Vector3 &v2);
Vector3 operator*(const Vector3 &v1, const Vector3 &v2);
Vector3 operator*(const Vector3 &v, double d);
Vector3 operator*(double d, const Vector3 &v);
Vector3 operator/(const Vector3 &v, double d);

double dot(const Vector3 &v1, const Vector3 &v2);
Vector3 cross(const Vector3 &v1, const Vector3 &v2);

// template<typename CharType>
// struct std::formatter<Vector3, CharType>
// {
//     bool color = false;
//     bool brackets = false;
//     CharType sep = ' ';

//     template<typename ParseContext>
//     constexpr auto parse(ParseContext &ctx) {
//         auto c = ctx.begin();

//         if (*c == CharType{'c'}) {
//             color = true;
//             ++c;
//         }

//         if (*c == CharType('?')) {
//             brackets = true;
//             ++c;
//         }

//         if (c != ctx.end() && *c != CharType{'}'}) {
//             sep = *c;
//             ++c;
//         }

//         return c;
//     }

//     template<typename FormatContext>
//     auto format(const Vector3 &v, FormatContext &ctx) const {
//         static Interval intensity{0.0, 0.999};
//         if (brackets) {
//             if (color) {
//                 return std::format_to(
//                     ctx.out(),
//                     "[{}, {}, {}]",
//                     static_cast<int>(256 * intensity.clamp(linearToGamma(v.r))),
//                     static_cast<int>(256 * intensity.clamp(linearToGamma(v.g))),
//                     static_cast<int>(256 * intensity.clamp(linearToGamma(v.b)))
//                 );
//             } else {
//                 return std::format_to(ctx.out(), "[{}, {}, {}]", v.x, v.y, v.z);
//             }
//         } else {
//             if (color) {
//                 double r = v.r;
//                 double g = v.g;
//                 double b = v.b;

//                 if (r != r) r = 0.0;
//                 if (g != g) g = 0.0;
//                 if (b != b) b = 0.0;

//                 return std::format_to(
//                     ctx.out(),
//                     "{1}{0}{2}{0}{3}",
//                     sep,
//                     static_cast<int>(256 * intensity.clamp(linearToGamma(r))),
//                     static_cast<int>(256 * intensity.clamp(linearToGamma(g))),
//                     static_cast<int>(256 * intensity.clamp(linearToGamma(b)))
//                 );
//             } else {
//                 return std::format_to(ctx.out(), "{1}{0}{2}{0}{3}", sep, v.x, v.y, v.z);
//             }
//         }
//     }
// };

#endif
