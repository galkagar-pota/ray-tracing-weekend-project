//
// Created by Gal Kagarlitsky on 21/06/2026.
//

#ifndef RAY_TRACYING_FRAMEBUFFER_H
#define RAY_TRACYING_FRAMEBUFFER_H

#include "color.h"

class framebuffer {
public:
    framebuffer(int w, int h) :
        width(w), height(h), buffer(w*h) {};

    void set(int x, int y, const gal::color& c) {
        buffer[x+y*width] = c;
    }

    gal::color get(int x, int y) const {
        return buffer[x+y*width];
    }

    void write_to(std::ostream& out) const {
        out << "P3\n" << width << " " << height << "\n255\n";
        for (int j=0; j<height; j++) {
            for (int i = 0; i < width; i++) {
                write_color(out , get(i,j));
            }
        }
    }

private:
    int width, height;
    std::vector<gal::color> buffer;
};

#endif //RAY_TRACYING_FRAMEBUFFER_H