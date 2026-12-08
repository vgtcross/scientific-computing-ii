#include "point2d.hpp"

struct point2d {
    double x, y;
    
    point2d operator-() {
        return point2d{-x, -y};
    }
    
    point2d operator+(point2d oth) {
        return point2d{x + oth.x, y + oth.y};
    }
    
    point2d operator-(point2d oth) {
        return point2d{x - oth.x, y - oth.y};
    }
    
    point2d operator*(double r) {
        return point2d{x * r, y * r};
    }
    
    point2d operator/(double r) {
        return point2d{x / r, y / r};
    }
    
    point2d operator+=(point2d oth) {
        x += oth.x;
        y += oth.y;
        return *this;
    }
    
    point2d operator-=(point2d oth) {
        x -= oth.x;
        y -= oth.y;
        return *this;
    }
    
    point2d operator*=(double r) {
        x *= r;
        y *= r;
        return *this;
    }
    
    point2d operator/=(double r) {
        x /= r;
        y /= r;
        return *this;
    }
    
    bool operator==(point2d oth) {
        return x == oth.x && y == oth.y;
    }
};

point2d operator*(double r, point2d a) {
    return a * r;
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
