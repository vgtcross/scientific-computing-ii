#pragma once

#include <string>
#include <vector>
#include "point2d.hpp"

struct Substance {
    // refractive index dispersion coefficients
    // refractiveIndex(wavelength) = A + B * exp(c * wavelength)
    double A, B, C;
    int index;

    Substance();
    Substance(std::string name);
};

struct LineSegment {
    Point2d start, end;
    int substanceSum;

    LineSegment();
    LineSegment(Point2d start, Point2d end, int substanceSum);
};

struct CircularArc {
    // endpoint, endpoint, center
    Point2d start, end, center;
    double radius;
    int substanceSum;
    
    // explanation todo
    CircularArc();
    CircularArc(double x1, double y1, double x2, double y2, double d, int substanceSum);
};

struct Ray {
    // represents the set of points {start + t * direction : t >= 0}
    // (direction is a unit vector)
    Point2d start, direction;
    double wavelength, intensity;
    int collisions;
    int currentSubstance;

    Ray();
    Ray(Point2d start, Point2d direction, double wavelenght, double intensity, int currentSubstance);
    Ray(Point2d start, Point2d direction, double wavelenght, double intensity, int currentSubstance, int collisions);

    void updateOnCollision(const Substance& from, const Substance& to, double t, const Point2d& unitNormalVector, std::vector<Ray>& rays);
};

Point2d target(const Ray& ray, double t);

LineSegment lineToTarget(const Ray& ray, double t);

Point2d mirrorDirectionOverNormalVector(const Ray& ray, const Point2d& unitNormalVector);

Point2d mirrorDirectionOverTangentVector(const Ray& ray, const Point2d& unitTangentVector);

double refractiveIndex(const Substance& substance, double wavelength);

double reflectionCoefficient(const Substance& from, const Substance& to, const Ray& ray, const Point2d& unitNormalVector);

Point2d refractionDirection(const Substance& from, const Substance& to, const Ray& ray, const Point2d& unitNormalVector);

double intersect(const Ray& ray, const LineSegment& line);

double intersect(const Ray& ray, const CircularArc& arc);
