#include <cmath>
#include "point2d.hpp"

Point2d::Point2d() {}

Point2d::Point2d(double x, double y)
    :   x(x), y(y) {}

Point2d operator-(Point2d a) {
    return Point2d{-a.x, -a.y};
}

Point2d operator+(Point2d a, Point2d b) {
    return Point2d{a.x + b.x, a.y + b.y};
}

Point2d operator-(Point2d a, Point2d b) {
    return Point2d{a.x - b.x, a.y - b.y};
}

Point2d operator*(Point2d a, double r) {
    return Point2d{a.x * r, a.y * r};
}

Point2d operator*(double r, Point2d a) {
    return Point2d{r * a.x, r * a.y};
}

Point2d operator/(Point2d a, double r) {
    return Point2d{a.x / r, a.y / r};
}

Point2d operator+=(Point2d &a, Point2d b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}

Point2d operator-=(Point2d &a, Point2d b) {
    a.x -= b.x;
    a.y -= b.y;
    return a;
}

Point2d operator*=(Point2d &a, double r) {
    a.x *= r;
    a.y *= r;
    return a;
}

Point2d operator/=(Point2d &a, double r) {
    a.x /= r;
    a.y /= r;
    return a;
}

bool operator==(Point2d a, Point2d b) {
    return a.x == b.x && a.y == b.y;
}

double dot(Point2d a, Point2d b) {
    return a.x * b.x + a.y * b.y;
}

double cross(Point2d a, Point2d b) {
    return a.x * b.y - a.y * b.x;
}

Point2d rotate90ccw(Point2d a) {
    return Point2d{-a.y, a.x};
}

double squareNorm(Point2d a) {
    return a.x*a.x + a.y*a.y;
}

double norm(Point2d a) {
    return std::sqrt(squareNorm(a));
}

Point2d normalize(Point2d a) {
    return a / norm(a);
}
