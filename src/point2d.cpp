#include <cmath>
#include "point2d.hpp"

point2d::point2d() {}

point2d::point2d(double x, double y)
    :   x(x), y(y) {}

point2d operator-(point2d a) {
    return point2d{-a.x, -a.y};
}

point2d operator+(point2d a, point2d b) {
    return point2d{a.x + b.x, a.y + b.y};
}

point2d operator-(point2d a, point2d b) {
    return point2d{a.x - b.x, a.y - b.y};
}

point2d operator*(point2d a, double r) {
    return point2d{a.x * r, a.y * r};
}

point2d operator*(double r, point2d a) {
    return point2d{r * a.x, r * a.y};
}

point2d operator/(point2d a, double r) {
    return point2d{a.x / r, a.y / r};
}

point2d operator+=(point2d &a, point2d b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}

point2d operator-=(point2d &a, point2d b) {
    a.x -= b.x;
    a.y -= b.y;
    return a;
}

point2d operator*=(point2d &a, double r) {
    a.x *= r;
    a.y *= r;
    return a;
}

point2d operator/=(point2d &a, double r) {
    a.x /= r;
    a.y /= r;
    return a;
}

double dot(point2d a, point2d b) {
    return a.x * b.x + a.y * b.y;
}

double cross(point2d a, point2d b) {
    return a.x * b.y - a.y * b.x;
}

point2d rotate90ccw(point2d a) {
    return point2d{-a.y, a.x};
}

double square_norm(point2d a) {
    return a.x*a.x + a.y*a.y;
}

double norm(point2d a) {
    return std::sqrt(square_norm(a));
}

point2d unit(point2d a) {
    return a / norm(a);
}
