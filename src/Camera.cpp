#include "Camera.h"

#include <cmath>
#include <functional>
#include <print>
#include <vector>
#include <thread>

#include "Common.h"
#include "Hittable.h"
#include "HittableList.h"
#include "Material.h"
#include "PDF.h"
#include "Ray.h"
#include "Vector3.h"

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
  background_color{0, 0, 0},
  m_image_height{100},
  m_pixel_samples_scale{1.0},
  m_pixel_origin{},
  m_pixel_delta_u{},
  m_pixel_delta_v{},
  m_u{1, 0, 0},
  m_v{0, 1, 0},
  m_w{0, 0, 1},
  m_defocus_disk_u{1, 0, 0},
  m_defocus_disk_v{0, 1, 0},
  m_sqrt_spp{1},
  m_inv_sqrt_spp{1}
{}

void Camera::render(const Hittable &world, const Hittable &lights, int num_threads) {
    initialize();
    RenderState state{world, lights, image_width, m_image_height};

    if (num_threads <= 0) {
        num_threads = std::thread::hardware_concurrency();
    }

    std::vector<std::thread> threads;
    if (num_threads <= 1) {
        std::println(stderr, "Not using threads");
        for (int j = 0; j < m_image_height; ++j) {
            renderLine(j, state);
        }
    } else {
        std::println(stderr, "Using {} threads", num_threads);
        for (int t = 0; t < num_threads; ++t) {
            threads.emplace_back(std::thread{
                &Camera::renderThread,
                this,
                t, num_threads,
                std::ref(state),
            });
        }
    }

    for (auto &t : threads) {
        t.join();
    }

    state.printStatus();
    std::fflush(stderr);

    std::print("P3\n{} {}\n255\n", image_width, m_image_height);
    static Interval intensity{0.0, 0.999};

    for (int j = 0; j < m_image_height; ++j) {
        for (int i = 0; i < image_width; ++i) {
            Vector3 &pix = state.buffer[(j * image_width) + i];
            std::print(
                "{} {} {} ", 
                static_cast<int>(256 * intensity.clamp(linearToGamma(pix.r))),
                static_cast<int>(256 * intensity.clamp(linearToGamma(pix.g))),
                static_cast<int>(256 * intensity.clamp(linearToGamma(pix.b)))
            );
        }
        std::print("\n");
    }

    std::println(stderr, "\nDone.");
}

void Camera::renderThread(int start, int step, RenderState &state) const {
    for (int j = start; j < m_image_height; j += step) {
        renderLine(j, state);
    }
}

void Camera::renderLine(int j, RenderState &state) const {
    state.printStatus();
    for (int i = 0; i < image_width; ++i) {
        Vector3 pixel_color{0, 0, 0};

        // Use 1 ray per stratum within the pixel.
        for (int s_j = 0; s_j < m_sqrt_spp; ++s_j) {
            for (int s_i = 0; s_i < m_sqrt_spp; ++s_i) {
                Ray r = getRay(i, j, s_i, s_j);
                Vector3 ray_color = rayColor(r, max_depth, state.world, state.lights);
                pixel_color += ray_color;
            }
        }

        pixel_color *= m_pixel_samples_scale;
        int pixel_num = (j * image_width) + i;
        state.buffer[pixel_num] = pixel_color;
    }
    state.remaining -= 1;
}

void Camera::initialize() {
    m_image_height = static_cast<int>(std::round(image_width / aspect_ratio));
    m_image_height = std::max(1, m_image_height);
    m_sqrt_spp = static_cast<int>(std::round(std::sqrt(samples_per_pixel)));
    samples_per_pixel = m_sqrt_spp * m_sqrt_spp;
    std::println(stderr, "Using actual samples per pixel: {}", samples_per_pixel);
    m_pixel_samples_scale = 1.0 / samples_per_pixel;
    m_inv_sqrt_spp = 1.0 / m_sqrt_spp;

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

Vector3 Camera::sampleSquareStratified(int s_i, int s_j) const {
    // Dividing the unit square in to samples_per_pixel strata (sub-squares or
    // maybe tiles), get a random point within the (s_i, s_j)-th stratum.
    double px = ((s_i + randomDouble()) * m_inv_sqrt_spp) - 0.5;
    double py = ((s_j + randomDouble()) * m_inv_sqrt_spp) - 0.5;
    return Vector3{px, py, 0};
}

Ray Camera::getRay(int i, int j, int s_i, int s_j) const {
    // Construct a camera ray originating from the defocus disk and directed at
    // a randomly (but stratified) sampled point around the pixel (i, j).
    Vector3 offset = sampleSquareStratified(s_i, s_j);
    Vector3 pixel_sample = m_pixel_origin
                        + ((i + offset.x) * m_pixel_delta_u)
                        + ((j + offset.y) * m_pixel_delta_v);

    Vector3 ray_origin = (defocus_angle <= 0) ? look_from : defocusDiskSample();
    Vector3 ray_direction = pixel_sample - ray_origin;
    double ray_time = randomDouble();
    return Ray{ray_origin, ray_direction, ray_time};
}

Vector3 Camera::rayColor(const Ray &r, int depth, const Hittable &world, const Hittable &lights) const {
    // If we've exceeded the recursion depth, there's no more light to be
    // gathered.
    if (depth <= 0) {
        return Vector3{0, 0, 0};
    }

    // If the ray doesn't hit anything, return the background color.
    HitRecord rec;
    if (!world.hit(r, Interval{0.001, RTW_INFINITY}, rec)) {
        return background_color;
    }

    ScatterRecord srec;
    Vector3 color_from_emission = rec.mat->emitted(r, rec, rec.u, rec.v, rec.p);

    // If there's no scattered ray, there's no need to recurse.
    if (!rec.mat->scatter(r, rec, srec)) {
        return color_from_emission;
    }

    if (srec.skip_pdf) {
        return color_from_emission + (srec.attenuation * rayColor(srec.skip_pdf_ray, depth - 1, world, lights));
    }

    auto pdf = srec.pdf;
    if (!lights.empty()) {
        auto light_ptr = std::make_shared<HittablePDF>(lights, rec.p);
        pdf = std::make_shared<MixturePDF>(light_ptr, pdf);
    }

    Ray scattered = Ray{rec.p, pdf->generate(), r.time()};
    double pdf_value = pdf->value(scattered.direction());

    double scattering_pdf = rec.mat->scatteringPdf(r, rec, scattered);
    Vector3 sample_color = rayColor(scattered, depth - 1, world, lights);
    Vector3 color_from_scatter = (srec.attenuation * scattering_pdf * sample_color) / pdf_value;
    return color_from_emission + color_from_scatter;
}

Vector3 Camera::defocusDiskSample() const {
    Vector3 p = Vector3::randomInUnitDisk();
    return look_from + (p.x * m_defocus_disk_u) + (p.y * m_defocus_disk_v);
}

RenderState::RenderState(const Hittable &w, const Hittable &ell, int image_width, int image_height)
: world{w},
  lights{ell},
  buffer{static_cast<std::vector<Vector3>::size_type>(image_width * image_height)},
  remaining{image_height},
  start_time{std::chrono::steady_clock::now()},
  m_scanlines{image_height}
{}

void RenderState::printStatus() const {
    std::chrono::duration<double, std::chrono::seconds::period> dur_s = std::chrono::steady_clock::now() - start_time;
    int remaining_ = remaining.load();
    int done = m_scanlines - remaining_;
    if (done > 0) {
        double rate = done / dur_s.count();
        double remaining_time = remaining_ / rate;
        std::print(stderr,
            "\rRendered {} scanlines in {:.3f} seconds, at {:.3f} / second. Approximately {:.3f} seconds remaining. Scanlines remaining: {}.  ",
            done, dur_s.count(), rate, remaining_time, remaining_);
        std::fflush(stderr);
    }
}
