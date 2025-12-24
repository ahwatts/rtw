#include <memory>

#include <CLI11.hpp>

#include "BVH.h"
#include "Camera.h"
#include "HittableList.h"
#include "Material.h"
#include "Sphere.h"
#include "Texture.h"
#include "Vector3.h"

int main(int argc, char **argv) {
    int image_width{400};
    int samples_per_pixel{100};

    CLI::App app;
    app.add_option("-w,--width", image_width, "Image width")->default_val(400);
    app.add_option("-s,--samples-per-pixel", samples_per_pixel, "Samples per pixel")->default_val(100);
    CLI11_PARSE(app, argc, argv);

    HittableList world{};

    auto checker = std::make_shared<Checkerboard>(0.32, Vector3{.2, .3, .1}, Vector3{.9, .9, .9});
    auto material_ground = std::make_shared<Lambertian>(checker);
    world.add(std::make_shared<Sphere>(Vector3{0, -1000, 0}, 1000, material_ground));

    for (int a = -11; a < 11; ++a) {
        for (int b = -11; b < 11; ++b) {
            Vector3 center{a + 0.9*randomDouble(), 0.2, b + 0.9*randomDouble()};

            if ((center - Vector3{4, 0.2, 0}).length() > 0.0) {
                double choose_mat = randomDouble();
                std::shared_ptr<Material> sphere_material;
                Vector3 center2 = center + Vector3{0, randomDouble(0, 0.5), 0};

                if (choose_mat < 0.8) {
                    // Diffuse
                    Vector3 albedo = Vector3::random() * Vector3::random();
                    sphere_material = std::make_shared<Lambertian>(albedo);
                    world.add(std::make_shared<Sphere>(center, center2, 0.2, sphere_material));
                } else if (choose_mat < 0.95) {
                    // Metal
                    Vector3 albedo = Vector3::random(0.5, 1);
                    double fuzz = randomDouble(0, 0.5);
                    sphere_material = std::make_shared<Metal>(albedo, fuzz);
                    world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                } else {
                    // Glass
                    sphere_material = std::make_shared<Dielectric>(1.5);
                    world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<Dielectric>(1.5);
    world.add(std::make_shared<Sphere>(Vector3{0, 1, 0}, 1.0, material1));

    auto material2 = std::make_shared<Lambertian>(Vector3{0.4, 0.2, 0.1});
    world.add(std::make_shared<Sphere>(Vector3{-4, 1, 0}, 1.0, material2));

    auto material3 = std::make_shared<Metal>(Vector3{0.7, 0.6, 0.5}, 0.0);
    world.add(std::make_shared<Sphere>(Vector3(4, 1, 0), 1.0, material3));

    world = HittableList{std::make_shared<BVHNode>(world)};

    Camera camera;
    camera.aspect_ratio = 16.0 / 9.0;

    camera.image_width = image_width;
    camera.samples_per_pixel = samples_per_pixel;

    camera.max_depth = 50;
    camera.vertical_fov = 20;
    camera.look_from = Vector3{13, 2, 3};
    camera.look_at = Vector3{0, 0, 0};
    camera.up = Vector3{0, 1, 0};

    camera.defocus_angle = 0.6;
    camera.focus_dist = 10;
    camera.render(world);

    return 0;
}
