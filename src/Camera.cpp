#include "Camera.h"

#include <cmath>
#include <print>

#include "Common.h"
#include "Hittable.h"
#include "Material.h"
#include "Ray.h"

Vector3 sampleSquare();

Camera::Camera()
: m_aspect_ratio{1.0},
  m_image_width{100},
  m_image_height{100},
  m_samples_per_pixel{1},
  m_max_depth{1},
  m_pixel_samples_scale{1.0},
  m_center{},
  m_pixel_origin{},
  m_pixel_delta_u{},
  m_pixel_delta_v{}
{
    initialize();
}

Camera::Camera(double aspect_ratio, int image_width, int samples_per_pixel, int max_depth)
: m_aspect_ratio{aspect_ratio},
  m_image_width{image_width},
  m_samples_per_pixel{samples_per_pixel},
  m_max_depth{max_depth},
  m_pixel_samples_scale{1.0 / samples_per_pixel},
  m_image_height{0},
  m_center{},
  m_pixel_origin{},
  m_pixel_delta_u{},
  m_pixel_delta_v{}
{
    initialize();
}

void Camera::render(const Hittable &world) {
    std::print("P3\n{} {}\n255\n", m_image_width, m_image_height);

    for (int j = 0; j < m_image_height; ++j) {
        std::print(stderr, "\rScanlines remaining: {} ", m_image_height - j);
        std::fflush(stderr);
        for (int i = 0; i < m_image_width; ++i) {
            Vector3 pixel_color{0, 0, 0};
            for (int sample = 0; sample < m_samples_per_pixel; ++sample) {
                Ray r = getRay(i, j);
                Vector3 ray_color = rayColor(r, m_max_depth, world);
                pixel_color += ray_color;
            }
            std::print("{:c} ", m_pixel_samples_scale * pixel_color);
        }
        std::print("\n");
    }

    std::println(stderr, "\rDone.                    ");
}

void Camera::initialize() {
    m_image_height = static_cast<int>(std::round(m_image_width / m_aspect_ratio));

    double focal_length = 1.0;
    double viewport_height = 2.0;
    double viewport_width = viewport_height * static_cast<double>(m_image_width) / static_cast<double>(m_image_height);
    m_center = Vector3{0.0, 0.0, 0.0};

    // Vectors across the horizontal and down the vertical.
    Vector3 viewport_u{viewport_width, 0, 0};
    Vector3 viewport_v{0, -viewport_height, 0};

    // Horizontal and vertical deltas from pixel to pixel.
    m_pixel_delta_u = viewport_u / m_image_width;
    m_pixel_delta_v = viewport_v / m_image_height;

    // The location of the upper left pixel.
    Vector3 viewport_upper_left = m_center - Vector3{0, 0, focal_length} - (viewport_u / 2) - (viewport_v / 2);
    m_pixel_origin = viewport_upper_left + 0.5*(m_pixel_delta_u + m_pixel_delta_v);
}

Vector3 sampleSquare() {
    return Vector3{randomDouble() - 0.5, randomDouble() - 0.5, 0};
}

Ray Camera::getRay(int i, int j) const {
    // Construct a camera ray originating from the (camera) origin an directed
    // at at a randomly sampled point around the pixel (i, j).
    Vector3 offset = sampleSquare();
    Vector3 pixel_sample = m_pixel_origin
                        + ((i + offset.x) * m_pixel_delta_u)
                        + ((j + offset.y) * m_pixel_delta_v);
    return Ray{m_center, pixel_sample - m_center};
}

Vector3 Camera::rayColor(const Ray &r, int depth, const Hittable &world) const {
    if (depth <= 0) {
        return Vector3{0, 0, 0};
    }

    HitRecord rec;
    if (world.hit(r, Interval{0.001, RTW_INFINITY}, rec)) {
        Ray scattered;
        Vector3 attenuation;
        if (rec.mat->scatter(r, rec, attenuation, scattered)) {
            return attenuation * rayColor(scattered, depth - 1, world);
        } else {
            return Vector3{0, 0, 0};
        }
    } else {
        Vector3 unit_direction = r.direction().normalized();
        double a = 0.5 * (unit_direction.y + 1.0);
        return (1.0 - a)*Vector3{1.0, 1.0, 1.0} + a*Vector3{0.5, 0.7, 1.0};
    }
}
