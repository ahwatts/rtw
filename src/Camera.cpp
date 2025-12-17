#include "Camera.h"

#include <cmath>
#include <functional>
#include <print>
#include <vector>
#include <thread>

#include "Common.h"
#include "Hittable.h"
#include "Material.h"
#include "Ray.h"
#include "Vector3.h"

Vector3 sampleSquare();

Camera::Camera()
: aspect_ratio{1.0},
  image_width{100},
  samples_per_pixel{1},
  max_depth{1},
  defocus_angle{0},
  focus_dist{10},
  look_from{0, 0, 0},
  look_at{0, 0, -1},
  up{0, 1, 0},
  m_image_height{100},
  m_pixel_samples_scale{1.0},
  m_pixel_origin{},
  m_pixel_delta_u{},
  m_pixel_delta_v{},
  m_u{1, 0, 0},
  m_v{0, 1, 0},
  m_w{0, 0, 1},
  m_defocus_disk_u{1, 0, 0},
  m_defocus_disk_v{0, 1, 0}
{}

void Camera::render(const Hittable &world) {
    initialize();
    std::vector<Vector3>::size_type num_pixels = image_width * m_image_height;
    std::vector<Vector3> frame_buffer{num_pixels};

    int num_threads = std::thread::hardware_concurrency();
    std::vector<std::thread> threads;
    std::println(stderr, "Using {} threads", num_threads);
    if (num_threads <= 1) {
        for (int j = 0; j < m_image_height; ++j) {
            renderLine(j, world, frame_buffer);
        }
    } else {
        for (int t = 0; t < num_threads; ++t) {
            threads.emplace_back(std::thread{
                &Camera::renderThread,
                this,
                t, num_threads,
                std::ref(world),
                std::ref(frame_buffer)
            });
        }
    }

    for (auto &t : threads) {
        std::println(stderr, "waiting on thread {}", t.get_id());
        t.join();
    }
    std::println(stderr, "all threads completed");

    std::print("P3\n{} {}\n255\n", image_width, m_image_height);

    for (int j = 0; j < m_image_height; ++j) {
        // std::print(stderr, "\rScanlines remaining: {} ", m_image_height - j);
        // std::fflush(stderr);
        for (int i = 0; i < image_width; ++i) {
            // Vector3 pixel_color{0, 0, 0};
            // for (int sample = 0; sample < samples_per_pixel; ++sample) {
            //     Ray r = getRay(i, j);
            //     Vector3 ray_color = rayColor(r, max_depth, world);
            //     pixel_color += ray_color;
            // }
            std::print("{:c} ", frame_buffer[(j * image_width) + i]);
        }
        std::print("\n");
    }

    std::println(stderr, "\rDone.                    ");
}

void Camera::renderThread(int start, int step, const Hittable &world, std::vector<Vector3> &buffer) const {
    for (int j = start; j < m_image_height; j += step) {
        std::println(stderr, "Thread ({}) {} rendering line {}/{}", std::this_thread::get_id(), start, j, m_image_height);
        renderLine(j, world, buffer);
    }
    std::println(stderr, "Thread {} finished", start);
}

void Camera::renderLine(int j, const Hittable &world, std::vector<Vector3> &buffer) const {
    for (int i = 0; i < image_width; ++i) {
        Vector3 pixel_color{0, 0, 0};
        for (int sample = 0; sample < samples_per_pixel; ++sample) {
            Ray r = getRay(i, j);
            Vector3 ray_color = rayColor(r, max_depth, world);
            pixel_color += ray_color;
        }
        pixel_color *= m_pixel_samples_scale;
        int pixel_num = (j * image_width) + i;
        buffer[pixel_num] = pixel_color;
    }
}

void Camera::initialize() {
    m_image_height = static_cast<int>(std::round(image_width / aspect_ratio));
    m_image_height = std::max(1, m_image_height);
    m_pixel_samples_scale = 1.0 / samples_per_pixel;

    // double focal_length = (look_at - look_from).length();
    double theta = degreesToRadians(vertical_fov);
    double h = std::tan(theta / 2.0);
    double viewport_height = 2.0 * h * focus_dist;
    double viewport_width = viewport_height * static_cast<double>(image_width) / static_cast<double>(m_image_height);

    m_w = (look_from - look_at).normalized();
    m_u = up.cross(m_w).normalized();
    m_v = m_w.cross(m_u);

    // Vectors across the horizontal and down the vertical.
    Vector3 viewport_u = viewport_width * m_u;
    Vector3 viewport_v = viewport_height * -m_v;

    // Horizontal and vertical deltas from pixel to pixel.
    m_pixel_delta_u = viewport_u / image_width;
    m_pixel_delta_v = viewport_v / m_image_height;

    // The location of the upper left pixel.
    Vector3 viewport_upper_left = look_from - (focus_dist * m_w) - (viewport_u / 2) - (viewport_v / 2);
    m_pixel_origin = viewport_upper_left + 0.5*(m_pixel_delta_u + m_pixel_delta_v);

    double defocus_radius = focus_dist * std::tan(degreesToRadians(defocus_angle / 2));
    m_defocus_disk_u = m_u * defocus_radius;
    m_defocus_disk_v = m_v * defocus_radius;
}

Vector3 sampleSquare() {
    return Vector3{randomDouble() - 0.5, randomDouble() - 0.5, 0};
}

Ray Camera::getRay(int i, int j) const {
    // Construct a camera ray originating from the defocus disk and directed at
    // a randomly sampled point around the pixel (i, j).
    Vector3 offset = sampleSquare();
    Vector3 pixel_sample = m_pixel_origin
                        + ((i + offset.x) * m_pixel_delta_u)
                        + ((j + offset.y) * m_pixel_delta_v);

    Vector3 ray_origin = (defocus_angle <= 0) ? look_from : defocusDiskSample();
    Vector3 ray_direction = pixel_sample - ray_origin;
    return Ray{ray_origin, ray_direction};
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

Vector3 Camera::defocusDiskSample() const
{
    Vector3 p = Vector3::randomInUnitDisk();
    return look_from + (p.x * m_defocus_disk_u) + (p.y * m_defocus_disk_v);
}
