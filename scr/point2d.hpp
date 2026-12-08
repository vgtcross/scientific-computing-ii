struct point2d {
    double x, y;
    
    point2d operator-();
    
    point2d operator+(point2d oth);
    point2d operator-(point2d oth);
    point2d operator*(double r);
    point2d operator/(double r);
    
    point2d operator+=(point2d oth);
    point2d operator-=(point2d oth);
    point2d operator*=(double r);
    point2d operator/=(double r);
    
    bool operator==(point2d oth);
};

point2d operator*(double r, point2d a);

double dot(point2d a, point2d b);
double cross(point2d a, point2d b);
point2d rotate90ccw(point2d a);
