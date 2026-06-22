//
// Created by Gal Kagarlitsky on 10/05/2026.
//

#ifndef RAY_TRACYING_INTERVAL_H
#define RAY_TRACYING_INTERVAL_H
#include <limits>
inline const double inf = std::numeric_limits<double>::infinity();

class interval {
    public:
    float min_, max_;
    interval() {
        min_ = inf;;
        max_ = -inf;
    };
    interval(double min, double max) : min_(min), max_(max) {};

    bool contains(double x) const {
        return x >= min_ && x <= max_;
    }
    bool surrounds(double x) const {
        return x > min_ && x < max_;
    }
    bool boundary(double x) const {
        return x==min_ || x==max_;
    }
    double clamp(double x) const {
        if (x < min_) return min_;
        if (x > max_) return max_;
        return x;
    }

    static const interval empty, universe;

};

const static interval empty(inf, -inf);
const static interval universe(-inf, inf);

#endif //RAY_TRACYING_INTERVAL_H