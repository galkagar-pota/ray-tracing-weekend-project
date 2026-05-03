#include <iostream>

#include "hitable.h"
#include "vec3.h"
#include "ray.h"
#include "sphere.h"

using namespace gal;

float hit_sphere(const vec3& center, float radius, const ray& r) {
    float a = dot(r.direction(), r.direction());
    float b = 2.0f * dot(r.origin() - center, r.direction());
    float c = dot(r.origin() - center , r.origin() - center) - radius * radius;
    float discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return -1.0f;
    }
    else {
        return (-b - sqrt(discriminant)) / (2.0f * a);
    }
}

vec3 color(const ray& r, hitable* world) {
    hit_record rec;
    if (world->hit(r, 0.0f, INFINITY, rec)) {
        return 0.5f * vec3(rec.normal.x() + 1 , rec.normal.y()+1, rec.normal.z()+1);
    }
    else {
        vec3 unit_direction = unit_vector(r.direction());
        float t = 0.5f * (unit_direction.y() + 1.0);
        return (1.0f-t)*vec3(1.0,1.0,1.0) + t *vec3(0.5, 0.7, 1.0);
    }
}


int main() {
    int nx = 200;
    int ny = 100;
    std::cout << "P3\n" << nx << " " << ny << "\n255\n";
    vec3 lower_left_corner = vec3(-2.0, -1.0, -1.0);
    vec3 horizontal = vec3(4.0, 0.0, 0.0);
    vec3 vertical = vec3(0.0, 2.0, 0.0);
    vec3 origin = vec3(0.0, 0.0, 0.0);
    hitable *list[2];
    list[0] = new sphere(vec3(0,0,-1.0) , 0.5f);
    list[1] = new sphere(vec3(0,-100.5,-1.0), 100.0);
    hitable* world = new hitable_list(list, 2);
    for (int j = ny - 1; j >= 0; j--) {
        for (int i = 0; i< nx ; i++) {
            float u = float(i)/float(nx);
            float v = float(j)/float(ny);
            ray r(origin, lower_left_corner + u*horizontal + v*vertical);
            vec3 p = r.point_at_param(2.0);
            vec3 col = color(r, world);
            int ir = int(255.99 * col[0]);
            int ig = int(255.99 * col[1]);
            int ib = int(255.99 * col[2]);
            std::cout << ir << " " << ig << " " << ib << "\n";
        }
    }
    return 0;
}