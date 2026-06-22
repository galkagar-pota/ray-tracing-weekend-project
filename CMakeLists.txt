cmake_minimum_required(VERSION 4.0)
project(ray_tracying)

set(CMAKE_CXX_STANDARD 20)

add_executable(ray_tracying main.cpp
        vec3.h
        ray.h
        ray.cpp
        hitable.h
        sphere.h
        material.h
        interval.h
        color.h
        camera.h
        utility.h
        framebuffer.h)
