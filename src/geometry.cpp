#include <algorithm>
#include <cmath>
#include "point2d.hpp"
#include "geometry.hpp"

circular_arc::circular_arc(double x1, double y1, double x2, double y2, double d) : start(point2d(x1, y1)), end(point2d(x2, y2)) {
    // start = point2d(x1, y1);
    // end = point2d(x2, y2);
    // if (d < 0) {
        // std::swap(start, end);
        // d = -d;
    // }
    // radius = d / 2 + square_norm(end - start) / (8 * d);
    // center = (start + end) / 2 - (radius - d) * rotate90ccw(end - start);
}

/*
    Returns the smallest nonnegative t, such that
    r.start + t*r.direction intersects the line segment l.
    If no such t exists, returns -1.
*/
double intersect(ray r, line_segment l) {
    double det = cross(r.direction, l.end - l.start);
    double t_r = cross(l.start - r.start, l.end - l.start) / det;
    double t_l = cross(l.start - r.start, r.direction) / det;
    
    if (t_l < 0 || t_l > 1 || t_r < 0)
        return -1;
    else
        return t_r;
}

/*
    Returns the smallest nonnegative t, such that
    r.start + t*r.direction intersects the circular arc.
    If no such t exists, returns -1.
*/
double intersect(ray r, circular_arc arc) {
    double a = square_norm(r.direction);
    double b = 2 * dot(r.direction, r.start - arc.center);
    double c = square_norm(r.start - arc.center) - arc.radius*arc.radius;
    
    if (b*b < 4*a*c)
        return -1;
    else {
        double t = -1;
        bool found = 0;
        double sqrt_D = std::sqrt(b*b - 4*a*c);
        double t1 = - 2*c / (sqrt_D + b);
        double t2 = - 2*c / (-sqrt_D + b);
        
        for (double t_opt : {t1, t2}) {
            if (t_opt >= 0) {
                if (!found)
                    t = t_opt;
                else
                    t = std::min(t, t_opt);
                
                found = 1;
            }
        }
        
        return t;
    }
}
