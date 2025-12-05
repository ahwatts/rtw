#include <cmath>
#include <cstdio>
#include <limits>
#include <memory>
#include <print>

#include "Hittable.h"
#include "HittableList.h"
#include "Ray.h"
#include "Sphere.h"
#include "Vector3.h"

const double infinity = std::numeric_limits<double>::infinity();

Vector3 ray_color(const Ray &r, const Hittable &world) {
    HitRecord rec;
    if (world.hit(r, 0, infinity, rec)) {
        return 0.5*(rec.normal + Vector3{1, 1, 1});
    } else {
        Vector3 unit_direction = r.direction().normalized();
        double a = 0.5 * (unit_direction.y + 1.0);
        return (1.0 - a)*Vector3{1.0, 1.0, 1.0} + a*Vector3{0.5, 0.7, 1.0};
    }
}

int main(int argc, char **argv) {
    // Image info
    double aspect_ratio = 16.0 / 9.0;
    int image_width = 1000;
    int image_height = static_cast<int>(std::round(image_width / aspect_ratio));
    image_height = (image_height < 1) ? 1 : image_height;

    // World.
    HittableList world{};
    world.add(std::make_shared<Sphere>(Vector3{0, 0, -1}, 0.5));
    world.add(std::make_shared<Sphere>(Vector3{0, -100.5, -1}, 100));

    // Camera info
    double focal_length = 1.0;
    double viewport_height = 2.0;
    double viewport_width = viewport_height * static_cast<double>(image_width) / static_cast<double>(image_height);
    Vector3 camera_center{0.0, 0.0, 0.0};

    // Vectors across the horizontal and down the vertical.
    Vector3 viewport_u{viewport_width, 0, 0};
    Vector3 viewport_v{0, -viewport_height, 0};

    // Horizontal and vertical deltas from pixel to pixel.
    Vector3 pixel_delta_u = viewport_u / image_width;
    Vector3 pixel_delta_v = viewport_v / image_height;

    // The location of the upper left pixel.
    Vector3 viewport_upper_left = camera_center - Vector3{0, 0, focal_length} - (viewport_u / 2) - (viewport_v / 2);
    Vector3 pixel00_loc = viewport_upper_left + 0.5*(pixel_delta_u + pixel_delta_v);

    // Render.
    std::print("P3\n{} {}\n255\n", image_width, image_height);

    for (int j = 0; j < image_height; ++j) {
        std::print(stderr, "\rScanlines remaining: {} ", image_height - j);
        std::fflush(stderr);
        for (int i = 0; i < image_width; ++i) {
            Vector3 pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
            Vector3 ray_direction = pixel_center - camera_center;
            Ray r{camera_center, ray_direction};

            Vector3 pixel_color = ray_color(r, world);

            std::print("{:c} ", pixel_color);
        }
        std::print("\n");
    }

    std::println(stderr, "\rDone.                    ");

    return 0;
}
