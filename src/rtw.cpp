#include <memory>

#include "Camera.h"
#include "HittableList.h"
#include "Sphere.h"
#include "Vector3.h"

int main(int argc, char **argv) {
    Camera camera{16.0 / 9.0, 1000, 10, 100};

    HittableList world{};
    world.add(std::make_shared<Sphere>(Vector3{0, 0, -1}, 0.5));
    world.add(std::make_shared<Sphere>(Vector3{0, -100.5, -1}, 100));

    camera.render(world);

    return 0;
}
