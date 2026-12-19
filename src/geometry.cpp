#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include "point2d.hpp"
#include "geometry.hpp"

LineSegment::LineSegment() {}

LineSegment::LineSegment(Point2d start, Point2d end, int substanceSum)
    : start(start), end(end), substanceSum(substanceSum) {}

CircularArc::CircularArc() {}

CircularArc::CircularArc(double x1, double y1, double x2, double y2, double d, int substanceSum) : start(Point2d(x1, y1)), end(Point2d(x2, y2)), substanceSum(substanceSum) {
    start = Point2d(x1, y1);
    end = Point2d(x2, y2);
    substanceSum = substanceSum;
    if (d < 0) {
        std::swap(start, end);
        d = -d;
    }
    radius = d / 2 + squareNorm(end - start) / (8 * d);
    center = (start + end) / 2 + (radius - d) * rotate90ccw(end - start) / norm(end - start);
}

Ray::Ray() {}

Ray::Ray(Point2d start, Point2d direction, double wavelength, double intensity, int currentSubstance) 
    : start(start), direction(direction), wavelength(wavelength), intensity(intensity), currentSubstance(currentSubstance), colissions(0) {}

Ray::Ray(Point2d start, Point2d direction, double wavelength, double intensity, int currentSubstance, int colissions) 
    : start(start), direction(direction), wavelength(wavelength), intensity(intensity), currentSubstance(currentSubstance), colissions(colissions) {}

void Ray::updateOnCollision(const Substance& from, const Substance& to, double t, const Point2d& unitNormalVector, std::vector<Ray>& rays) {
    Point2d refractionVector = refractionDirection(from, to, *this, unitNormalVector);
    const double temporaryAttenuationFactor = 0.69;
    intensity *= temporaryAttenuationFactor;
    // total reflection check
    if (squareNorm(refractionVector) >= 0.5){
        // refracted ray
        double SchlickFactor = reflectionCoefficient(from, to, *this, unitNormalVector);
        Ray newRay = Ray(target(*this, t), refractionVector, wavelength, intensity * (1.0 - SchlickFactor), to.index, colissions++);
        rays.push_back(newRay);
        intensity *= SchlickFactor;
    }
    start = target(*this, t);
    direction = mirrorDirectionOverNormalVector(*this, unitNormalVector);
}

Substance::Substance() : A(1), B(0), C(0), index(0) {}

Substance::Substance(std::string name) {
    // Approximations for the visible spectrum [380, 780] nm
    // More details in ../misc/refractive_index_data/README.md
    if (name == "air") {
        A = 1.000273;
        B = 0;
        C = 0;
        index = 1;
    } else if (name == "diamond") {
        A = 2.402267366931862;
        B = 1.2760263812026205;
        C = -7.77554635735111e-3;
        index = 2;
    } else if (name == "quartz-glass") {
        A = 1.4515545628262472;
        B = 0.15517475778106554;
        C = -5.323246734144456e-3;
        index = 3;
    } else if (name == "soda-lime-glass") {
        A = 1.5148220507413401;
        B = 0.17797093712063408;
        C = -5.186004988929985e-3;
        index = 4;
    } else if (name == "water") {
        A = 1.3280330262165363;
        B = 0.07918667016226584;
        C = -4.8919233821491375e-3;
        index = 5;
    } else {
        A = 1;
        B = 0;
        C = 0;
        index = 0;
    }
}

Point2d target(const Ray& ray, double t) {
    return ray.start + t * ray.direction;
}

LineSegment lineToTarget(const Ray& ray, double t) {
    return LineSegment(ray.start, target(ray, t), ray.currentSubstance);
}

Point2d mirrorDirectionOverNormalVector(const Ray& ray, const Point2d& unitNormalVector) {
    return ray.direction - (2 * dot(ray.direction, unitNormalVector)) * unitNormalVector;
}

Point2d mirrorDirectionOverTangentVector(const Ray& ray, const Point2d& unitTangentVector) {
    return -(ray.direction - (2 * dot(ray.direction, unitTangentVector)) * unitTangentVector);
}

double refractiveIndex(const Substance& substance, double wavelength) {
    return substance.A + substance.B * std::exp(substance.C * wavelength);
}

double reflectionCoefficient(const Substance& from, const Substance& to, const Ray& ray, const Point2d& unitNormalVector) {
    double refractiveIndex_from = refractiveIndex(from, ray.wavelength);
    double refractiveIndex_to = refractiveIndex(to, ray.wavelength);
    double R_0 = std::pow((refractiveIndex_from - refractiveIndex_to) / (refractiveIndex_from + refractiveIndex_to), 2);
    double cosTheta = std::abs(dot(ray.direction, unitNormalVector));
    return R_0 + (1 - R_0) * std::pow(1 - cosTheta, 5);
}

Point2d refractionDirection(const Substance& from, const Substance& to, const Ray& ray, const Point2d& unitNormalVector) {
    // wavelenght dependency of refractve index
    double refractiveIndexRatio = refractiveIndex(from, ray.wavelength) / refractiveIndex(to, ray.wavelength);
    double rayNormalCrossProduct = cross(ray.direction, unitNormalVector);
    // total reflection
    if (rayNormalCrossProduct * refractiveIndexRatio >= 1.0) return Point2d(0, 0);
    // Snell's law
    double rayNormalRelativeDirection = dot(unitNormalVector, ray.direction) >= 0 ? 1 : -1;
    double perpendicularComponent = rayNormalRelativeDirection * rayNormalCrossProduct * refractiveIndexRatio;
    Point2d perpendicularToNormal = -rotate90ccw(perpendicularComponent * unitNormalVector);
    Point2d parallelToNormal = rayNormalRelativeDirection * std::sqrt(1 - std::pow(perpendicularComponent, 2)) * unitNormalVector;
    return perpendicularToNormal + parallelToNormal;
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
        double sqrt_D = std::sqrt(b*b - 4*c);
        double t1 = (-b + sqrt_D) / 2;
        double t2 = (-b - sqrt_D) / 2;
        
        for (double t_opt : {t1, t2}) {
            if (t_opt >= eps && cross(target(ray, t_opt) - arc.start, arc.end - arc.start) >= 0) {
                t = std::min(t, t_opt);
            }
        }
        
        return t;
    }
}
