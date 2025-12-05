#ifndef _RTW_CAMERA_H_
#define _RTW_CAMERA_H_

#include "Vector3.h"

class Hittable;
class Ray;

class Camera {
public:
    Camera();
    Camera(double aspect_ratio, int image_width, int samples_per_pixel, int max_depth);

    void render(const Hittable &world);

private:
    void initialize();
    Ray getRay(int i, int j) const;
    Vector3 rayColor(const Ray &r, int depth, const Hittable &world) const;

    // Image info.
    double m_aspect_ratio;
    int m_image_width, m_image_height;
    int m_samples_per_pixel;
    int m_max_depth;

    double m_pixel_samples_scale;

    // Camera location.
    Vector3 m_center;

    // Location of pixel 0, 0
    Vector3 m_pixel_origin;

    // Horizontal and vertical deltas from pixel to pixel.
    Vector3 m_pixel_delta_u, m_pixel_delta_v;
};

#endif
