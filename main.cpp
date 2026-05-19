#include <iostream>

#include "camera.h"
#include "color.h"
#include "hitable.h"
#include "interval.h"
#include "material.h"
#include "vec3.h"
#include "ray.h"
#include "sphere.h"

using namespace gal;

int main() {

    auto mat_ground = std::make_shared<lambertian>(color(0.5,0.5,0.5));
    auto mat_center = std::make_shared<lambertian>(color(0.7,0.2,0.1));
    auto mat_left = std::make_shared<metal>(color(0.2,0.7,0.1) , 0.7);
    // auto mat_right = std::make_shared<metal>(color(0.1,0.2,0.7), 0.3);
    auto mat_right = std::make_shared<dielectic>(1.5);

    hitable_list world;
    world.add(std::make_shared<sphere>(point3(-1.0,0,-1.0) , 0.5f, mat_left));
    world.add(std::make_shared<sphere>(point3(0,0,-1.0) , 0.5f, mat_center));
    world.add(std::make_shared<sphere>(point3(1.0,0,-1.0) , 0.5f, mat_right));
    world.add(std::make_shared<sphere>(point3(0,-100.5,-1.0), 100.0 , mat_ground));
    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 1600;

    cam.render(world);

    return 0;
}