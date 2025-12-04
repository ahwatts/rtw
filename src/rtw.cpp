#include <cmath>
#include <cstdio>
#include <print>

#include "Vector3.h"

int main(int argc, char **argv) {
    int image_height = 256;
    int image_width = 256;

    std::print("P3\n{} {}\n255\n", image_width, image_height);

    for (int j = 0; j < image_height; ++j) {
        std::print(stderr, "\rScanlines remaining: {} ", image_height - j);
        std::fflush(stderr);
        for (int i = 0; i < image_width; ++i) {
            double r = static_cast<double>(i) / (image_width - 1);
            double g = static_cast<double>(j) / (image_height - 1);
            double b = 0.0;

            int ir = static_cast<int>(std::floor(r * 255.999));
            int ig = static_cast<int>(std::floor(g * 255.999));
            int ib = static_cast<int>(std::floor(b * 255.999));

            std::print("{} {} {} ", ir, ig, ib);
        }
        std::print("\n");
    }

    std::println(stderr, "\rDone.                    ");

    Vector3 v{0.0, 1.0, 0.0};
    std::println(stderr, "v = {0}, or {0:color}", v);
    return 0;
}
