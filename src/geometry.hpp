#pragma once

#include <string>
#include <vector>
#include "point2d.hpp"

struct Substance {
    double opticalDensity;

    Substance();
    Substance(double opticalDensity);
    Substance(std::string name);
};

struct LineSegment {
    Point2d start, end;

    LineSegment();
    LineSegment(Point2d start, Point2d end);
};

struct Ray {
    // represents the set of points {start + t * direction : t >= 0}
    // (direction is a unit vector)
    Point2d start, direction;
    double wavelength, intensity;
    int colissions;

    Ray();

    Ray(Point2d start, Point2d direction, double wavelenght, double intensity);
    
    Ray(Point2d start, Point2d direction, double wavelenght, double intensity, int colissions);

    void updateOnCollision(const Substance& from, const Substance& to, double t, const Point2d& normalizedNormalVector, std::vector<Ray>& rays);
};

Point2d target(const Ray& ray, double t);

LineSegment lineToTarget(const Ray& ray, double t);

Point2d mirrorDirectionOverNormalVector(const Ray& ray, const Point2d& normalizedNormalVector);

Point2d mirrorDirectionOverTangentVector(const Ray& ray, const Point2d& normalizedTangentVector);

double reflectionCoefficient(const Substance& from, const Substance& to, const Ray& ray, const Point2d& normalizedNormalVector);

Point2d refractionDirection(const Substance& from, const Substance& to, const Ray& ray, const Point2d& normalizedNormalVector);

struct CircularArc {
    // endpoint, endpoint, center
    Point2d start, end, center;
    double radius;
    
    // explanation todo
    CircularArc(double x1, double y1, double x2, double y2, double d);
};

double intersect(const Ray& r, const LineSegment& l);

double intersect(const Ray& r, const CircularArc& c);
