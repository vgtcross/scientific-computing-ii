#pragma once

#include "point2d.hpp"

struct LineSegment {
    Point2d start, end;

    LineSegment();
    LineSegment(Point2d start, Point2d end);
};

struct Ray {
    // represents the set of points {start + t * direction : t >= 0}
    // (direction is a unit vector)
    Point2d start, direction;
    double wavelenght;
    double intensity;
    int colissions;

    Ray();

    Ray(Point2d start, Point2d direction, double wavelenght, double intensity);
    
    Ray(Point2d start, Point2d direction, double wavelenght, double intensity, int colissions);

    Point2d target(double t);

    LineSegment lineToTarget(double t);

    Point2d mirrorDirectionOverNormalVector(Point2d& normalizedNormalVector);

    Point2d mirrorDirectionOverTangentVector(Point2d& normalizedTangentVector);
};

struct Substance {
    double opticalDensity;

    Substance();
    Substance(double opticalDensity);
};

double reflectionCoefficient(Substance& from, Substance& to, Ray& ray, Point2d& normalizedNormalVector);

struct CircularArc {
    // endpoint, endpoint, center
    Point2d start, end, center;
    double radius;
    
    // explanation todo
    CircularArc(double x1, double y1, double x2, double y2, double d);
};

double intersect(Ray r, LineSegment l);

double intersect(Ray r, CircularArc c);
