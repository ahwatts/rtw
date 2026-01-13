cmake_minimum_required(VERSION 4.1.0)
project(rtw)
find_package(SDL3)
add_executable(rtw
    src/AABB.cpp
    src/BVH.cpp
    src/Camera.cpp
    src/Common.cpp
    src/ConstantMedium.cpp
    src/Hittable.cpp
    src/HittableList.cpp
    src/Interval.cpp
    src/Quad.cpp
    src/Material.cpp
    src/Perlin.cpp
    src/Ray.cpp
    src/RtwImage.cpp
    src/Sphere.cpp
    src/Texture.cpp
    src/Vector3.cpp
    src/rtw.cpp)
target_compile_features(rtw PUBLIC cxx_std_23)
target_include_directories(rtw PRIVATE vendor/CLI11 vendor/stb)
target_link_libraries(rtw PRIVATE SDL3::SDL3)
