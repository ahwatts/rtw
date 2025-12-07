#include <memory>

#include "Camera.h"
#include "HittableList.h"
#include "Material.h"
#include "Sphere.h"
#include "Vector3.h"

int main(int argc, char **argv) {
    HittableList world{};
    std::shared_ptr<Material> material_ground = std::make_shared<Lambertian>(Vector3{0.8, 0.8, 0.0});
    std::shared_ptr<Material> material_center = std::make_shared<Lambertian>(Vector3{0.1, 0.2, 0.5});
    std::shared_ptr<Material> material_left =   std::make_shared<Dielectric>(1.5);
    std::shared_ptr<Material> material_bubble = std::make_shared<Dielectric>(1.0 / 1.5);
    std::shared_ptr<Material> material_right =  std::make_shared<Metal>(Vector3{0.8, 0.6, 0.2}, 1.0);
    world.add(std::make_shared<Sphere>(Vector3{ 0, -100.75, -2.0}, 100, material_ground));
    world.add(std::make_shared<Sphere>(Vector3{ 0,    0,    -2.5},   0.75, material_center));
    world.add(std::make_shared<Sphere>(Vector3{-1.5,  0,    -2.0},   0.75, material_left));
    world.add(std::make_shared<Sphere>(Vector3{-1.5,  0,    -2.0},   0.60, material_bubble));
    world.add(std::make_shared<Sphere>(Vector3{ 1.5,  0,    -2.0},   0.75, material_right));

    Camera camera{16.0 / 9.0, 1000, 50, 10};
    camera.render(world);

    return 0;
}
