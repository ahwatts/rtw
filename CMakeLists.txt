cmake_minimum_required(VERSION 4.2.0)
project(rtw)
add_executable(rtw
    src/Ray.cpp
    src/Vector3.cpp
    src/rtw.cpp)
target_compile_features(rtw PUBLIC cxx_std_23)
