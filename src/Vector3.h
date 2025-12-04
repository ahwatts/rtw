#ifndef _RTW_VEC3_H_
#define _RTW_VEC3_H_

#include <format>
#include <string>
#include <print>

class Vector3 {
public:
    Vector3();
    Vector3(double e0, double e1, double e2);

    double operator[](int i) const;
    double& operator[](int i);
    Vector3 operator-() const;
    Vector3& operator*=(double t);
    Vector3& operator/=(double t);

    double length() const;
    double lengthSquared() const;

    inline double dot(const Vector3 &v) const;
    inline Vector3 cross(const Vector3 &v) const;
    inline Vector3& normalize();
    inline Vector3 normalized() const;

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

inline Vector3 operator+(const Vector3 &v1, const Vector3 &v2);
inline Vector3 operator-(const Vector3 &v1, const Vector3 &v2);
inline Vector3 operator*(const Vector3 &v1, const Vector3 &v2);
inline Vector3 operator*(const Vector3 &v, double d);
inline Vector3 operator*(double d, const Vector3 &v);
inline Vector3 operator/(const Vector3 &v, double d);

inline double dot(const Vector3 &v1, const Vector3 &v2);
inline Vector3 cross(const Vector3 &v1, const Vector3 &v2);

template<typename CharType>
struct std::formatter<Vector3, CharType>
{
    bool color = false;
    bool brackets = false;
    CharType sep = ' ';

    template<typename ParseContext>
    constexpr auto parse(ParseContext &ctx) {
        auto c = ctx.begin();

        if (*c == CharType{'c'}) {
            color = true;
            ++c;
        }

        if (*c == CharType('?')) {
            brackets = true;
            ++c;
        }

        if (c != ctx.end() && *c != CharType{'}'}) {
            sep = *c;
            ++c;
        }

        return c;
    }

    template<typename FormatContext>
    auto format(const Vector3 &v, FormatContext &ctx) const {
        if (brackets) {
            if (color) {
                return std::format_to(
                    ctx.out(),
                    "[{}, {}, {}]",
                    static_cast<int>(255.999 * v.r),
                    static_cast<int>(255.999 * v.g),
                    static_cast<int>(255.999 * v.b)
                );
            } else {
                return std::format_to(ctx.out(), "[{}, {}, {}]", v.x, v.y, v.z);
            }
        } else {
            if (color) {
                return std::format_to(
                    ctx.out(),
                    "{1}{0}{2}{0}{3}",
                    sep,
                    static_cast<int>(255.999 * v.r),
                    static_cast<int>(255.999 * v.g),
                    static_cast<int>(255.999 * v.b)
                );
            } else {
                return std::format_to(ctx.out(), "{1}{0}{2}{0}{3}", sep, v.x, v.y, v.z);
            }
        }
    }
};

#endif
