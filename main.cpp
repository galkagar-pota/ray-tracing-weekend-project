#include <iostream>

#include "camera.h"
#include "color.h"
#include "hitable.h"
#include "interval.h"
#include "vec3.h"
#include "ray.h"
#include "sphere.h"

using namespace gal;

int main() {

    hitable_list world;
    world.add(std::make_shared<sphere>(point3(-1.0,0,-1.0) , 0.5f, color(0.2,0.7,0.1), true));
    world.add(std::make_shared<sphere>(point3(0,0,-1.0) , 0.5f, color(0.7,0.2,0.1), false));
    world.add(std::make_shared<sphere>(point3(1.0,0,-1.0) , 0.5f, color(0.1,0.2,0.7), true));
    world.add(std::make_shared<sphere>(point3(0,-100.5,-1.0), 100.0 , color(0.5,0.5,0.5), false));
    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 400;

    cam.render(world);

    return 0;
}