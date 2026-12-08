#pragma once

#include "point2d.hpp"

struct line_segment {
    point2d a, b;
}

struct circular_arc {
    // endpoint, endpoint, center
    point2d a, b, center;
}

struct ray {
    // represents the set of points {start + t*direction : t >= 0}
    // direction should be a unit vector
    point2d start, direction;
}

double intersect(ray r, line_segment l);

double intersect(ray r, circular_arc c);
