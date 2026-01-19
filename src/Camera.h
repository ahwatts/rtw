#ifndef _RTW_CAMERA_H_
#define _RTW_CAMERA_H_

#include <atomic>
#include <chrono>
#include <vector>

#include "Vector3.h"

class Hittable;
class Ray;

class RenderState {
public:
    RenderState(const Hittable &w, const Hittable &lights, int image_width, int image_height);

    void printStatus() const;

    const Hittable &world;
    const Hittable &lights;
    std::vector<Vector3> buffer;
    std::atomic_int remaining;
    std::chrono::time_point<std::chrono::steady_clock> start_time;

private:
    int m_scanlines;
};

class Camera {
public:
    Camera();

    void render(const Hittable &world, const Hittable &lights, int num_threads);

    double aspect_ratio;
    int image_width;
    double vertical_fov;

    Vector3 look_from;
    Vector3 look_at;
    Vector3 up;

    int samples_per_pixel;
    int max_depth;

    double defocus_angle;
    double focus_dist;

    Vector3 background_color;

private:
    void initialize();
    Vector3 sampleSquareStratified(int s_i, int s_j) const;
    Ray getRay(int i, int j, int s_i, int s_j) const;
    Vector3 rayColor(const Ray &r, int depth, const Hittable &world, const Hittable &lights) const;
    Vector3 defocusDiskSample() const;
    void renderThread(int start, int step, RenderState &state) const;
    void renderLine(int row, RenderState &state) const;

    int m_image_height;
    double m_pixel_samples_scale;

    // Location of pixel 0, 0
    Vector3 m_pixel_origin;

    // Horizontal and vertical deltas from pixel to pixel.
    Vector3 m_pixel_delta_u, m_pixel_delta_v;

    Vector3 m_u, m_v, m_w;
    Vector3 m_defocus_disk_u, m_defocus_disk_v;

    int m_sqrt_spp;
    double m_inv_sqrt_spp;
};

#endif
