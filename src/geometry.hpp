#pragma once

#include "point2d.hpp"

struct line_segment {
    point2d start, end;
};

struct circular_arc {
    // endpoint, endpoint, center
    point2d start, end, center;
    double radius;
    
    // explanation todo
    circular_arc(double x1, double y1, double x2, double y2, double d);
};

struct ray {
    // represents the set of points {start + t*direction : t >= 0}
    // (direction should be a unit vector)
    point2d start, direction;
};

double intersect(ray r, line_segment l);

double intersect(ray r, circular_arc c);
