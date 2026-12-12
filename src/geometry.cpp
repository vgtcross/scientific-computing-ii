#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include "point2d.hpp"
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

Ray::Ray(Point2d start, Point2d direction, double wavelength, double intensity) 
    : start(start), direction(direction), wavelength(wavelength), intensity(intensity), colissions(0)
{
}

Ray::Ray(Point2d start, Point2d direction, double wavelength, double intensity, int colissions) 
    : start(start), direction(direction), wavelength(wavelength), intensity(intensity), colissions(colissions)
{
}

void Ray::updateOnCollision(const Substance& from, const Substance& to, double t, const Point2d& normalizedNormalVector, std::vector<Ray>& rays) {
    Point2d refractionVector = refractionDirection(from, to, *this, normalizedNormalVector);
    const double temporaryAttenuationFactor = 0.69;
    const double temporaryEpsilon = 1e-10;
    intensity *= temporaryAttenuationFactor;
    // total reflection check
    if (squareNorm(refractionVector) != 0.0){
        // refracted ray
        double SchlickFactor = reflectionCoefficient(from, to, *this, normalizedNormalVector);
        Ray newRay = Ray(target(*this, t) + temporaryEpsilon * refractionVector, refractionVector, wavelength, intensity * (1 - SchlickFactor), colissions++);
        rays.push_back(newRay);
        intensity *= SchlickFactor;
    }
    start = target(*this, t);
    direction = mirrorDirectionOverNormalVector(*this, normalizedNormalVector);
    start += temporaryEpsilon * direction;
}

Point2d target(const Ray& ray, double t) {
    return ray.start + t * ray.direction;
}

LineSegment lineToTarget(const Ray& ray, double t) {
    return LineSegment(ray.start, target(ray, t));
}

Point2d mirrorDirectionOverNormalVector(const Ray& ray, const Point2d& normalizedNormalVector) {
    return ray.direction - (2 * dot(ray.direction, normalizedNormalVector)) * normalizedNormalVector;
}

Point2d mirrorDirectionOverTangentVector(const Ray& ray, const Point2d& normalizedTangentVector) {
    return -(ray.direction - (2 * dot(ray.direction, normalizedTangentVector)) * normalizedTangentVector);
}

Substance::Substance()
{
}

Substance::Substance(double opticalDensity)
    : opticalDensity(opticalDensity)
{
}

Substance::Substance(std::string name)
{
    // Straight from wikipedia
    if (name == "air"){
        opticalDensity = 1.000273;
    } else 
    if (name == "water"){
        opticalDensity = 1.333;
    } else 
    if (name == "ethanol"){
        opticalDensity = 1.361;
    } else 
    if (name == "ice"){
        opticalDensity = 1.31;
    } else 
    if (name == "diamond"){
        opticalDensity = 2.417;
    } else 
    if (name == "vegetable oil"){
        opticalDensity = 1.47;
    } else 
    if (name == "flint glass"){
        opticalDensity = 1.60;
    } else {
        opticalDensity = 1.0;
    }
    
}

double reflectionCoefficient(const Substance& from, const Substance& to, const Ray& ray, const Point2d& normalizedNormalVector) {
    // Schlick approximation (wavelenght dependency to be implemented)
    double R_0 = std::pow((from.opticalDensity - to.opticalDensity) / (from.opticalDensity + to.opticalDensity), 2);
    double cosTheta = dot(ray.direction, normalizedNormalVector);
    return R_0 + (1 - R_0) * std::pow(1 - cosTheta, 5);
}

Point2d refractionDirection(const Substance& from, const Substance& to, const Ray& ray, const Point2d& normalizedNormalVector){
    // wavelenght dependency to optical density
    double opticalDensityRatio = from.opticalDensity / to.opticalDensity;
    double rayNormalCrossProduct = cross(ray.direction, normalizedNormalVector);
    // total reflection
    if (rayNormalCrossProduct * opticalDensityRatio >= 1) return Point2d(0, 0);
    // Snell's law
    double rayNormalRelativeDirection = dot(normalizedNormalVector, ray.direction) >= 0 ? 1 : -1;
    double perpendicularComponent = rayNormalRelativeDirection * rayNormalCrossProduct * opticalDensityRatio;
    Point2d perpendicularToNormal = -rotate90ccw(perpendicularComponent * normalizedNormalVector);
    Point2d parallelToNormal = rayNormalRelativeDirection * std::sqrt(1 - std::pow(perpendicularComponent, 2)) * normalizedNormalVector;
    return perpendicularToNormal + parallelToNormal;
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
    If no such t exists, returns positive infinity.
*/
double intersect(const Ray& ray, const LineSegment& line) {
    const double eps = 1e-12;
    double det = cross(ray.direction, line.end - line.start);
    double t_ray = cross(line.start - ray.start, line.end - line.start) / det;
    double t_line = cross(line.start - ray.start, ray.direction) / det;
    
    if (t_line < 0 || t_line > 1 || t_ray < eps)
        return std::numeric_limits<double>::infinity();
    else
        return t_ray;
}

/*
    Returns the smallest nonnegative t, such that
    r.start + t*r.direction intersects the circular arc.
    If no such t exists, returns positive infinity.
*/
double intersect(const Ray& ray, const CircularArc& arc) {
    const double eps = 1e-12;
    double b = 2 * dot(ray.direction, ray.start - arc.center);
    double c = squareNorm(ray.start - arc.center) - arc.radius*arc.radius;
    
    if (b*b < 4*c)
        return std::numeric_limits<double>::infinity();
    else {
        double t = std::numeric_limits<double>::infinity();
        bool found = 0;
        double sqrt_D = std::sqrt(b*b - 4*c);
        double t1 = (-b + sqrt_D) / 2;
        double t2 = (-b - sqrt_D) / 2;
        
        for (double t_opt : {t1, t2}) {
            if (t_opt >= eps && cross(target(ray, t_opt) - arc.start, arc.end - arc.start) >= 0) {
                t = std::min(t, t_opt);
                
                found = 1;
            }
        }
        
        return t;
    }
}
