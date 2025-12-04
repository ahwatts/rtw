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
            std::print("{:c} ", Vector3{
                static_cast<double>(i) / (image_width - 1),
                static_cast<double>(j) / (image_height - 1),
                0.0
            });
        }
        std::print("\n");
    }

    std::println(stderr, "\rDone.                    ");
    return 0;
}
