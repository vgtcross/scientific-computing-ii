#pragma once

struct Point2d {
    double x, y;

    Point2d();
    
    Point2d(double x, double y);
};

Point2d operator-(Point2d a);
    
Point2d operator+(Point2d a, Point2d b);
Point2d operator-(Point2d a, Point2d b);
Point2d operator*(Point2d a, double r);
Point2d operator*(double r, Point2d a);
Point2d operator/(Point2d a, double r);

Point2d operator+=(Point2d &a, Point2d b);
Point2d operator-=(Point2d &a, Point2d b);
Point2d operator*=(Point2d &a, double r);
Point2d operator/=(Point2d &a, double r);

bool operator==(Point2d a, Point2d b);

double dot(Point2d a, Point2d b);
double cross(Point2d a, Point2d b);
Point2d rotate90ccw(Point2d a);
double squareNorm(Point2d a);
double norm(Point2d a);
Point2d normalize(Point2d a);
