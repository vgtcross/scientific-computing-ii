#include <algorithm>
#include <cmath>
#include "Point2d.hpp"
#include "geometry.hpp"

LineSegment::LineSegment()
{
}

LineSegment::LineSegment(Point2d start, Point2d end)
    : start(start), end(end)
{
}

Ray::Ray()
{
}

Ray::Ray(Point2d start, Point2d direction, double wavelenght, double intensity) 
    : start(start), direction(direction), intensity(intensity), colissions(0)
{
}

Ray::Ray(Point2d start, Point2d direction, double wavelenght, double intensity, int colissions) 
    : start(start), direction(direction), intensity(intensity), colissions(colissions)
{
}

Point2d Ray::target(double t) {
    return start + t * direction;
}

LineSegment Ray::lineToTarget(double t) {
    return LineSegment(start, target(t));
}

Point2d Ray::mirrorDirectionOverNormalVector(Point2d& normalizedNormalVector) {
    return direction - (2 * dot(direction, normalizedNormalVector)) * normalizedNormalVector;
}

Point2d Ray::mirrorDirectionOverTangentVector(Point2d& normalizedTangentVector) {
    return -(direction - (2 * dot(direction, normalizedTangentVector)) * normalizedTangentVector);
}

Substance::Substance()
{
}

Substance::Substance(double opticalDensity)
    : opticalDensity(opticalDensity)
{
}

double reflectionCoefficient(Substance& from, Substance& to, Ray& ray, Point2d& normalizedNormalVector) {
    // Schlick approximation (wavelenght dependency to be implemented)
    double R_0 = std::pow((from.opticalDensity - to.opticalDensity) / (from.opticalDensity + to.opticalDensity), 2);
    double cosTheta = dot(ray.direction, normalizedNormalVector);
    return R_0 + (1 - R_0) * std::pow(1 - cosTheta, 5);
}

CircularArc::CircularArc(double x1, double y1, double x2, double y2, double d) : start(Point2d(x1, y1)), end(Point2d(x2, y2)) {
    start = Point2d(x1, y1);
    end = Point2d(x2, y2);
    if (d < 0) {
        std::swap(start, end);
        d = -d;
    }
    radius = d / 2 + squareNorm(end - start) / (8 * d);
    center = (start + end) / 2 + (radius - d) * rotate90ccw(end - start) / norm(end - start);
}

/*
    Returns the smallest nonnegative t, such that
    r.start + t*r.direction intersects the line segment l.
    If no such t exists, returns -1.
*/
double intersect(Ray r, LineSegment l) {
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
double intersect(Ray r, CircularArc arc) {
    double a = 1;
    double b = 2 * dot(r.direction, r.start - arc.center);
    double c = squareNorm(r.start - arc.center) - arc.radius*arc.radius;
    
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
