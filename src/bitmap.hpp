// Inspiration from Aerideus (Youtube)
#pragma once

#include <vector>
#include <functional>
#include "geometry.hpp"

struct Color{
    double r, g, b;

    Color();
    Color(double r, double g, double b);
};

Color operator+(Color a, Color b);
Color operator-(Color a, Color b);
Color operator*(double a, Color b);
Color operator*(Color a, double b);
Color operator/(Color a, double b);

Color operator+=(Color &a, Color b);
Color operator-=(Color &a, Color b);
Color operator*=(Color &a, double r);
Color operator/=(Color &a, double r);

Color wavelengthToRGB(double wavelength);

class Bitmap {
private:
    std::vector<Color> colors;
    
    void drawLine(const Point2d& point1, const Point2d& point2, const Color& color, std::function<void(Point2d, const Color&)> updateColor);
    
    void drawArc(const CircularArc& arc, const Color& color, std::function<void(Point2d, const Color&)> updateColor);

public:
    int width, height;

    Bitmap(int width, int height);

    Color getColor(int x_position, int y_position);

    Color getColor(Point2d point);
    
    void setColor(int x_position, int y_position, const Color& color);
    
    void setColor(Point2d point, const Color& color);
    
    void setBlack(int x_position, int y_position);

    void addColor(int x_position, int y_position, const Color& color);
    
    void addColor(Point2d point, const Color& color);
    
    void drawLineAddColor(const Point2d& point1, const Point2d& point2, const Color& color);

    void drawLineAddColor(const LineSegment& line, const Color& color);

    void drawLineSetColor(const Point2d& point1, const Point2d& point2, const Color& color);
    
    void drawLineSetColor(const LineSegment& line, const Color& color);
    
    void drawArcAddColor(const CircularArc& arc, const Color& color);
    
    void drawArcSetColor(const CircularArc& arc, const Color& color);

    void save(const char* path);
};
