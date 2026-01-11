#include <memory>
#include <print>

#include <CLI11.hpp>

#include "BVH.h"
#include "Camera.h"
#include "ConstantMedium.h"
#include "HittableList.h"
#include "Material.h"
#include "Quad.h"
#include "Sphere.h"
#include "Texture.h"
#include "Vector3.h"

struct Scene {
    HittableList world;
    Camera camera;
};

void setupDefaultSpheres(Scene &scene, bool bouncing);
void setupCheckeredSpheres(Scene &scene);
void setupEarth(Scene &scene);
void setupPerlinSpheres(Scene &scene);
void setupQuads(Scene &scene);
void setupSimpleLight(Scene &scene);
void setupCornellBox(Scene &scene);
void setupCornellSmoke(Scene &scene);

int main(int argc, char **argv) {
    int image_width{400};
    int samples_per_pixel{100};
    bool bouncing{false};
    bool threads{true};
    int num_threads{0};

    CLI::App app;
    app.add_option("-w,--width", image_width, "Image width")->default_val(400);
    app.add_option("-q,--quality", samples_per_pixel, "Quality (Samples per pixel)")->default_val(100);
    app.add_flag("--threads,!--no-threads", threads, "Enable / disable threaded rendering");
    app.add_option("-t,--num-threads", num_threads, "Specify the number of threads for rendering (default is number of processors)");

    auto default_app = app.add_subcommand("default", "Render the default spheres image");
    default_app->add_flag("-b,--bouncing", bouncing, "Make the default spheres scene have bouncing spheres");

    app.add_subcommand("checkered", "Render the checkered spheres image");
    app.add_subcommand("earth", "Render the earth image");
    app.add_subcommand("perlin_spheres", "Render the Perlin spheres image");
    app.add_subcommand("quads", "Render the quads image");
    app.add_subcommand("simple_light", "Render the simple light scene");
    app.add_subcommand("cornell_box", "Render the Cornell Box");
    app.add_subcommand("cornell_smoke", "Render the Cornell Box w/ smoke");

    CLI11_PARSE(app, argc, argv);

    if (!threads) {
        num_threads = 1;
    }

    std::println(stderr, "Scene width: {}\nSamples per pixel: {}", image_width, samples_per_pixel);

    Scene scene;
    scene.camera.image_width = image_width;
    scene.camera.samples_per_pixel = samples_per_pixel;

    if (app.got_subcommand("checkered")) {
        std::println(stderr, "Rendering checkered spheres scene");
        setupCheckeredSpheres(scene);
    } else if (app.got_subcommand("earth")) {
        std::println(stderr, "Rendering earth scene");
        setupEarth(scene);
    } else if (app.got_subcommand("perlin_spheres")) {
        std::println(stderr, "Rendering Perlin spheres scene");
        setupPerlinSpheres(scene);
    } else if (app.got_subcommand("quads")) {
        std::println(stderr, "Rendering quads scene");
        setupQuads(scene);
    } else if (app.got_subcommand("simple_light")) {
        std::println(stderr, "Rendering simple lights scene");
        setupSimpleLight(scene);
    } else if (app.got_subcommand("cornell_box")) {
        std::println(stderr, "Rendering Cornell Box");
        setupCornellBox(scene);
    } else if (app.got_subcommand("cornell_smoke")) {
        std::println(stderr, "Rendering Cornell Box with smoke");
        setupCornellSmoke(scene);
    } else {
        std::println(stderr, "Rendering default spheres scene\nBouncing: {}", bouncing);
        setupDefaultSpheres(scene, bouncing);
    }

    scene.camera.render(scene.world, num_threads);

    return 0;
}

void setupDefaultSpheres(Scene &scene, bool bouncing) {
    auto checker = std::make_shared<Checkerboard>(0.32, Vector3{.2, .3, .1}, Vector3{.9, .9, .9});
    auto material_ground = std::make_shared<Lambertian>(checker);
    scene.world.add(std::make_shared<Sphere>(Vector3{0, -1000, 0}, 1000, material_ground));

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
                    if (bouncing) {
                        scene.world.add(std::make_shared<Sphere>(center, center2, 0.2, sphere_material));
                    } else {
                        scene.world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                    }
                } else if (choose_mat < 0.95) {
                    // Metal
                    Vector3 albedo = Vector3::random(0.5, 1);
                    double fuzz = randomDouble(0, 0.5);
                    sphere_material = std::make_shared<Metal>(albedo, fuzz);
                    scene.world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                } else {
                    // Glass
                    sphere_material = std::make_shared<Dielectric>(1.5);
                    scene.world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
                }
            }
        }
    }

    auto material1 = std::make_shared<Dielectric>(1.5);
    scene.world.add(std::make_shared<Sphere>(Vector3{0, 1, 0}, 1.0, material1));

    auto material2 = std::make_shared<Lambertian>(Vector3{0.4, 0.2, 0.1});
    scene.world.add(std::make_shared<Sphere>(Vector3{-4, 1, 0}, 1.0, material2));

    auto material3 = std::make_shared<Metal>(Vector3{0.7, 0.6, 0.5}, 0.0);
    scene.world.add(std::make_shared<Sphere>(Vector3(4, 1, 0), 1.0, material3));

    scene.world = HittableList{std::make_shared<BVHNode>(scene.world)};

    scene.camera.aspect_ratio = 16.0 / 9.0;
    scene.camera.max_depth = 50;
    scene.camera.vertical_fov = 20;
    scene.camera.look_from = Vector3{13, 2, 3};
    scene.camera.look_at = Vector3{0, 0, 0};
    scene.camera.up = Vector3{0, 1, 0};

    scene.camera.defocus_angle = 0.6;
    scene.camera.focus_dist = 10;

    scene.camera.background_color = Vector3(0.70, 0.80, 1.00);
}

void setupCheckeredSpheres(Scene &scene) {
    auto checker = std::make_shared<Checkerboard>(0.32, Vector3{.2, .3, .1}, Vector3{.9, .9, .9});
    scene.world.add(std::make_shared<Sphere>(Vector3{0, -10, 0}, 10, std::make_shared<Lambertian>(checker)));
    scene.world.add(std::make_shared<Sphere>(Vector3{0,  10, 0}, 10, std::make_shared<Lambertian>(checker)));

    scene.camera.aspect_ratio = 16.0 / 9.0;
    scene.camera.max_depth = 50;
    scene.camera.vertical_fov = 20;
    scene.camera.look_from = Vector3{13, 2, 3};
    scene.camera.look_at = Vector3{0, 0, 0};
    scene.camera.up = Vector3{0, 1, 0};
    scene.camera.defocus_angle = 0;
    scene.camera.background_color = Vector3(0.70, 0.80, 1.00);
}

void setupEarth(Scene &scene) {
    auto earth_texture = std::make_shared<ImageTexture>("earthmap.jpg");
    auto earth_surface = std::make_shared<Lambertian>(earth_texture);
    scene.world.add(std::make_shared<Sphere>(Vector3{0, 0, 0}, 2, earth_surface));

    scene.camera.aspect_ratio = 16.0 / 9.0;
    scene.camera.max_depth = 50;
    scene.camera.vertical_fov = 20;
    scene.camera.look_from = Vector3{0, 0, 12};
    scene.camera.look_at = Vector3{0, 0, 0};
    scene.camera.up = Vector3{0, 1, 0};
    scene.camera.defocus_angle = 0;
    scene.camera.background_color = Vector3(0.70, 0.80, 1.00);
}

void setupPerlinSpheres(Scene &scene) {
    auto perlin_texture = std::make_shared<NoiseTexture>(4);
    scene.world.add(std::make_shared<Sphere>(Vector3{0, -1000, 0}, 1000, std::make_shared<Lambertian>(perlin_texture)));
    scene.world.add(std::make_shared<Sphere>(Vector3{0, 2, 0}, 2, std::make_shared<Lambertian>(perlin_texture)));

    scene.camera.aspect_ratio = 16.0 / 9.0;
    scene.camera.max_depth = 50;
    scene.camera.vertical_fov = 20;
    scene.camera.look_from = Vector3{13, 2, 3};
    scene.camera.look_at = Vector3{0, 0, 0};
    scene.camera.up = Vector3{0, 1, 0};
    scene.camera.defocus_angle = 0;
    scene.camera.background_color = Vector3(0.70, 0.80, 1.00);
}

void setupQuads(Scene &scene) {
    auto left_red = std::make_shared<Lambertian>(Vector3{1.0, 0.2, 0.2});
    auto back_green = std::make_shared<Lambertian>(Vector3{0.2, 1.0, 0.2});
    auto right_blue = std::make_shared<Lambertian>(Vector3{0.2, 0.2, 1.0});
    auto upper_orange = std::make_shared<Lambertian>(Vector3{1.0, 0.5, 0.0});
    auto lower_teal = std::make_shared<Lambertian>(Vector3{0.2, 0.8, 0.8});

    scene.world.add(std::make_shared<Quad>(Vector3{-3, -2,  5}, Vector3{ 0,  0, -4}, Vector3{ 0,  4,  0}, left_red));
    scene.world.add(std::make_shared<Quad>(Vector3{-2, -2,  0}, Vector3{ 4,  0,  0}, Vector3{ 0,  4,  0}, back_green));
    scene.world.add(std::make_shared<Quad>(Vector3{ 3, -2,  1}, Vector3{ 0,  0,  4}, Vector3{ 0,  4,  0}, right_blue));
    scene.world.add(std::make_shared<Quad>(Vector3{-2,  3,  1}, Vector3{ 4,  0,  0}, Vector3{ 0,  0,  4}, upper_orange));
    scene.world.add(std::make_shared<Quad>(Vector3{-2, -3,  5}, Vector3{ 4,  0,  0}, Vector3{ 0,  0, -4}, lower_teal));

    scene.camera.aspect_ratio = 1.0;
    scene.camera.max_depth = 50;
    scene.camera.vertical_fov = 80;
    scene.camera.look_from = Vector3{0, 0, 9};
    scene.camera.look_at = Vector3{0, 0, 0};
    scene.camera.up = Vector3{0, 1, 0};
    scene.camera.defocus_angle = 0;
    scene.camera.background_color = Vector3(0.70, 0.80, 1.00);
}

void setupSimpleLight(Scene &scene) {
    auto tex = std::make_shared<NoiseTexture>(4);

    scene.world.add(std::make_shared<Sphere>(Vector3{0, -1000, 0}, 1000, std::make_shared<Lambertian>(tex)));
    scene.world.add(std::make_shared<Sphere>(Vector3{0, 2, 0}, 2, std::make_shared<Lambertian>(tex)));

    auto light = std::make_shared<DiffuseLight>(Vector3{4,4,4});
    scene.world.add(std::make_shared<Sphere>(Vector3{0, 7, 0}, 2, light));
    scene.world.add(std::make_shared<Quad>(Vector3{3, 1, -2}, Vector3{2, 0, 0}, Vector3{0, 2, 0}, light));

    scene.camera.aspect_ratio = 16.0 / 9.0;
    scene.camera.max_depth = 50;
    scene.camera.background_color = Vector3{0, 0, 0};
    scene.camera.vertical_fov = 20;
    scene.camera.look_from = Vector3{26, 3, 6};
    scene.camera.look_at = Vector3(0, 2, 0);
    scene.camera.up = Vector3(0, 1, 0);
    scene.camera.defocus_angle = 0;
}

void setupCornellBox(Scene &scene) {
    auto red = std::make_shared<Lambertian>(Vector3{0.65, 0.05, 0.05});
    auto white = std::make_shared<Lambertian>(Vector3{0.73, 0.73, 0.73});
    auto green = std::make_shared<Lambertian>(Vector3{0.12, 0.45, 0.15});
    auto light = std::make_shared<DiffuseLight>(Vector3{15, 15, 15});

    scene.world.add(std::make_shared<Quad>(Vector3{555, 0, 0}, Vector3{0, 555, 0}, Vector3{0, 0, 555}, green));
    scene.world.add(std::make_shared<Quad>(Vector3{0, 0, 0}, Vector3{0, 555, 0}, Vector3{0, 0, 555}, red));
    scene.world.add(std::make_shared<Quad>(Vector3{343, 554, 332}, Vector3{-130, 0, 0}, Vector3{0, 0, -105}, light));
    scene.world.add(std::make_shared<Quad>(Vector3{0, 0, 0}, Vector3{555, 0, 0}, Vector3{0, 0, 555}, white));
    scene.world.add(std::make_shared<Quad>(Vector3{555, 555, 555}, Vector3{-555, 0, 0}, Vector3{0, 0, -555}, white));
    scene.world.add(std::make_shared<Quad>(Vector3{0, 0, 555}, Vector3{555, 0, 0}, Vector3{0, 555, 0}, white));

    std::shared_ptr<Hittable> box1 = make_box(Vector3{0, 0, 0}, Vector3{165, 330, 165}, white);
    box1 = std::make_shared<RotateY>(box1, 15);
    box1 = std::make_shared<Translate>(box1, Vector3{265, 0, 295});
    scene.world.add(box1);

    std::shared_ptr<Hittable> box2 = make_box(Vector3{0, 0, 0}, Vector3{165, 165, 165}, white);
    box2 = std::make_shared<RotateY>(box2, -18);
    box2 = std::make_shared<Translate>(box2, Vector3{130, 0, 65});
    scene.world.add(box2);

    scene.camera.aspect_ratio = 1.0;
    scene.camera.max_depth = 50;
    scene.camera.background_color = Vector3{0, 0, 0};
    scene.camera.vertical_fov = 40;
    scene.camera.look_from = Vector3{278, 278, -800};
    scene.camera.look_at = Vector3(278, 278, 0);
    scene.camera.up = Vector3(0, 1, 0);
    scene.camera.defocus_angle = 0;
}

void setupCornellSmoke(Scene &scene) {
    auto red = std::make_shared<Lambertian>(Vector3{0.65, 0.05, 0.05});
    auto white = std::make_shared<Lambertian>(Vector3{0.73, 0.73, 0.73});
    auto green = std::make_shared<Lambertian>(Vector3{0.12, 0.45, 0.15});
    auto light = std::make_shared<DiffuseLight>(Vector3{7, 7, 7});

    scene.world.add(std::make_shared<Quad>(Vector3{555, 0, 0}, Vector3{0, 555, 0}, Vector3{0, 0, 555}, green));
    scene.world.add(std::make_shared<Quad>(Vector3{0, 0, 0}, Vector3{0, 555, 0}, Vector3{0, 0, 555}, red));
    scene.world.add(std::make_shared<Quad>(Vector3{113, 554, 127}, Vector3{330, 0, 0}, Vector3{0, 0, 305}, light));
    scene.world.add(std::make_shared<Quad>(Vector3{0, 555, 0}, Vector3{555, 0, 0}, Vector3{0, 0, 555}, white));
    scene.world.add(std::make_shared<Quad>(Vector3{0, 0, 0}, Vector3{555, 0, 0}, Vector3{0, 0, 555}, white));
    scene.world.add(std::make_shared<Quad>(Vector3{0, 0, 555}, Vector3{555, 0, 0}, Vector3{0, 555, 0}, white));

    std::shared_ptr<Hittable> box1 = make_box(Vector3{0, 0, 0}, Vector3{165, 330, 165}, white);
    box1 = std::make_shared<RotateY>(box1, 15);
    box1 = std::make_shared<Translate>(box1, Vector3{265, 0, 295});
    scene.world.add(std::make_shared<ConstantMedium>(box1, 0.01, Vector3{0, 0, 0}));

    std::shared_ptr<Hittable> box2 = make_box(Vector3{0, 0, 0}, Vector3{165, 165, 165}, white);
    box2 = std::make_shared<RotateY>(box2, -18);
    box2 = std::make_shared<Translate>(box2, Vector3{130, 0, 65});
    scene.world.add(std::make_shared<ConstantMedium>(box2, 0.01, Vector3{1, 1, 1}));

    scene.camera.aspect_ratio = 1.0;
    scene.camera.max_depth = 50;
    scene.camera.background_color = Vector3{0, 0, 0};
    scene.camera.vertical_fov = 40;
    scene.camera.look_from = Vector3{278, 278, -800};
    scene.camera.look_at = Vector3(278, 278, 0);
    scene.camera.up = Vector3(0, 1, 0);
    scene.camera.defocus_angle = 0;
}
