#pragma once

struct point2d {
    double x, y;

    point2d();
    point2d(double x, double y);
};

point2d operator-(point2d a);
    
point2d operator+(point2d a, point2d b);
point2d operator-(point2d a, point2d b);
point2d operator*(point2d a, double r);
point2d operator*(double r, point2d a);
point2d operator/(point2d a, double r);

point2d operator+=(point2d &a, point2d b);
point2d operator-=(point2d &a, point2d b);
point2d operator*=(point2d &a, double r);
point2d operator/=(point2d &a, double r);

bool operator==(point2d a, point2d b);

double dot(point2d a, point2d b);
double cross(point2d a, point2d b);
point2d rotate90ccw(point2d a);
double square_norm(point2d a);
double norm(point2d a);
point2d unit(point2d a);
