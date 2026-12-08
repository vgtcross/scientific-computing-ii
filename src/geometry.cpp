#pragma once

#include "point2d.hpp"
#include "geometry.hpp"


/*
    Returns the smallest nonnegative t, such that
    r.start + t*r.direction intersects the line segment l.
    If no such t exists, returns -1.
*/
double intersect(ray r, line_segment l) {
    double mul = 1 / cross(r.direction);
}

/*
    Returns the smallest nonnegative t, such that
    r.start + t*r.direction intersects the circular arc c.
    If no such t exists, returns -1.
*/
double intersect(ray r, circular_arc c) {
    
}
