// Inspiration to Bitmap implementation from Aerideus (Youtube)

#include <iostream>
#include <fstream>
#include <cmath>
#include <array>
#include "point2d.hpp"
#include "bitmap.hpp"
#include "geometry.hpp"

Color::Color()
    : r(0), g(0), b(0) {}

Color::Color(double r, double g ,double b)
    : r(r), b(b), g(g) {}

Color operator+(Color a, Color b) {
    return Color(a.r + b.r, a.g + b.g, a.b + b.b);
}

Color operator-(Color a, Color b) {
    return Color(a.r - b.r, a.g - b.g, a.b - b.b);
}
Color operator*(double a, Color b) {
    return Color(a * b.r, a * b.g, a * b.b);
}
Color operator*(Color a, double b) {
    return Color(b * a.r, b * a.g, b * a.b);
}
Color operator/(Color a, double b) {
    return Color(a.r / b, a.g / b, a.b / b);
}

Color operator+=(Color &a, Color b) {
    a.r += b.r;
    a.g += b.g;
    a.b += b.b;
    return a;
}

Color operator-=(Color &a, Color b) {
    a.r -= b.r;
    a.g -= b.g;
    a.b -= b.b;
    return a;
}

Color operator*=(Color &a, double b) {
    a.r *= b;
    a.g *= b;
    a.b *= b;
    return a;
}

Color operator/=(Color &a, double b) {
    a.r /= b;
    a.g /= b;
    a.b /= b;
    return a;
}

bool operator==(Color a, Color b) {
    return (a.r == b.r && b.g == a.g && a.b == b.b);
}

// Source - https://stackoverflow.com/a/14917481
// Posted by Tarcísio G. Rodrigues, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-10, License - CC BY-SA 4.0
// Converted to C++ and fixed too many bugs

Color wavelengthToRGB(double wavelength) {
    const double gamma = 0.80;
    
    double red, green, blue;

    if ((wavelength >= 380) && (wavelength < 440)) {
        red = -(wavelength - 440) / (440 - 380);
        green = 0.0;
        blue = 1.0;
    } else if ((wavelength >= 440) && (wavelength < 490)) {
        red = 0.0;
        green = (wavelength - 440) / (490 - 440);
        blue = 1.0;
    } else if ((wavelength >= 490) && (wavelength < 510)) {
        red = 0.0;
        green = 1.0;
        blue = -(wavelength - 510) / (510 - 490);
    } else if ((wavelength >= 510) && (wavelength < 580)) {
        red = (wavelength - 510) / (580 - 510);
        green = 1.0;
        blue = 0.0;
    } else if ((wavelength >= 580) && (wavelength < 645)) {
        red = 1.0;
        green = -(wavelength - 645) / (645 - 580);
        blue = 0.0;
    } else if ((wavelength >= 645) && (wavelength < 781)) {
        red = 1.0;
        green = 0.0;
        blue = 0.0;
    } else {
        red = 0.0;
        green = 0.0;
        blue = 0.0;
    }

    // intensity_factor to adjust values near the vision limits

    double intensityFactor;

    if ((wavelength >= 380) && (wavelength < 420)) {
        intensityFactor = 0.3 + 0.7 * (wavelength - 380) / (420 - 380);
    } else if ((wavelength >= 420) && (wavelength < 701)) {
        intensityFactor = 1.0;
    } else if ((wavelength >= 701) && (wavelength < 781)) {
        intensityFactor = 0.3 + 0.7 * (780 - wavelength) / (780 - 700);
    } else {
        intensityFactor = 0.0;
    }

    Color color(
        red == 0.0 ? 0 : (int)std::pow(red * intensityFactor, gamma),
        green == 0.0 ? 0 : (int)std::pow(green * intensityFactor, gamma),
        blue == 0.0 ? 0 : (int)std::pow(blue * intensityFactor, gamma)
    );

    return color;
}


Bitmap::Bitmap(int width, int height)
    : width(width), height(height), colors(std::vector<Color>(width * height)) {}

Color Bitmap::getColor(int x_position, int y_position) {
    return colors[y_position * width + x_position];
}

Color Bitmap::getColor(Point2d point) {
    return getColor((int) point.x, (int) point.y);
}

void Bitmap::setColor(int x_position, int y_position, const Color& color) {
    colors[y_position * width + x_position].g = color.g;
    colors[y_position * width + x_position].r = color.r;
    colors[y_position * width + x_position].b = color.b;
}

void Bitmap::setColor(Point2d point, const Color& color) {
    setColor((int) point.x, (int) point.y, color);
}

void Bitmap::setBlack(int x_position, int y_position) {
    colors[y_position * width + x_position].r = 0.0;
    colors[y_position * width + x_position].g = 0.0;
    colors[y_position * width + x_position].b = 0.0;
}

void Bitmap::addColor(int x_position, int y_position, const Color& color) {
    colors[y_position * width + x_position].r += color.r;
    colors[y_position * width + x_position].g += color.g;
    colors[y_position * width + x_position].b += color.b;
}

void Bitmap::addColor(Point2d point, const Color& color) {
    addColor((int) point.x, (int) point.y, color);
}

void Bitmap::drawLineSetColor(const Point2d& point1, const Point2d& point2, const Color& color) {
    Point2d cd1 = Point2d(point1.x, point1.y);
    Point2d cd2 = Point2d(point2.x, point2.y);

    double dx = cd1.x - cd2.x;
    double dy = cd1.y - cd2.y;

    double k = dy / dx;
    double inv_k = 1.0 / k;

    if (-1 > k || k > 1) {
        if (cd1.y > cd2.y) {
            Point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.y <= cd2.y) {
            if (cd1.y >= 0 && cd1.y < height && cd1.x >= 0 && cd1.x < width) {
                setColor((int) cd1.x, (int) cd1.y, color);
            }
            cd1.y += 1;
            cd1.x += inv_k;
        }
    } else {
        if (cd1.x > cd2.x) {
            Point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.x <= cd2.x) {
            if (cd1.y >= 0 && cd1.y < height && cd1.x >= 0 && cd1.x < width) {
                setColor((int) cd1.x, (int) cd1.y, color);
            }
            cd1.x += 1;
            cd1.y += k;
        }   
    }
}

void Bitmap::drawLineSetColor(const LineSegment& line, const Color& color) {
    drawLineSetColor(line.start, line.end, color);
}

void Bitmap::drawLineAddColor(const Point2d& point1, const Point2d& point2, const Color& color) {
    Point2d cd1 = Point2d(point1.x, point1.y);
    Point2d cd2 = Point2d(point2.x, point2.y);

    double dx = cd1.x - cd2.x;
    double dy = cd1.y - cd2.y;

    double k = dy / dx;
    double inv_k = 1.0 / k;

    if (-1 > k || k > 1) {
        if (cd1.y > cd2.y) {
            Point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.y <= cd2.y) {
            if (cd1.y >= 0 && cd1.y < height && cd1.x >= 0 && cd1.x < width) {
                addColor((int) cd1.x, (int) cd1.y, color);
            }
            cd1.y += 1;
            cd1.x += inv_k;
        }
    } else {
        if (cd1.x > cd2.x) {
            Point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.x <= cd2.x) {
            if (cd1.y >= 0 && cd1.y < height && cd1.x >= 0 && cd1.x < width) {
                addColor((int) cd1.x, (int) cd1.y, color);
            }
            cd1.x += 1;
            cd1.y += k;
        }   
    }
}

void Bitmap::drawLineAddColor(const LineSegment& line, const Color& color) {
    drawLineAddColor(line.start, line.end, color);
}

void Bitmap::drawArcSetColor(const CircularArc& arc, const Color& color) {
    double x = arc.radius;
    double y = 0.0;
    
    Point2d arc_vector = arc.end - arc.start;
    
    while (y <= x) {
        std::array<Point2d, 8> reflections = {
            Point2d(x,  y),  Point2d(y,  x),
            Point2d(x, -y),  Point2d(y, -x),
            Point2d(-x, y),  Point2d(-y, x),
            Point2d(-x, -y), Point2d(-y, -x)
        };
        
        for (auto& reflection : reflections) {
            Point2d point_vector = reflection + arc.center;
            if (cross(point_vector - arc.start, arc_vector) >= 0 && point_vector.y >= 0 && point_vector.y < height && point_vector.x >= 0 && point_vector.x < width){
                setColor((int) (point_vector.x), (int) (point_vector.y), color);
            }
        }
        
        y += 1;
        double d = x * x + y * y;
        if (d > arc.radius*arc.radius) {
            x -= 1;
        }
    }
}

void Bitmap::drawArcAddColor(const CircularArc& arc, const Color& color) {
    double x = arc.radius;
    double y = 0.0;

    Point2d arc_vector = arc.end - arc.start;
        
    while (y <= x) {
        std::array<Point2d, 8> reflections = {
            Point2d(x,  y),  Point2d(y,  x),
            Point2d(x, -y),  Point2d(y, -x),
            Point2d(-x, y),  Point2d(-y, x),
            Point2d(-x, -y), Point2d(-y, -x)
        };
        
        for (auto& reflection : reflections) {
            Point2d point_vector = reflection + arc.center;
            if (cross(point_vector - arc.start, arc_vector) >= 0 && point_vector.y >= 0 && point_vector.y < height && point_vector.x >= 0 && point_vector.x < width){
                addColor((int) (point_vector.x), (int) (point_vector.y), color);
            }
        }
        
        y += 1;
        double d = x * x + y * y;
        if (d > arc.radius*arc.radius) {
            x -= 1;
        }
    }
}

void Bitmap::save(const char* path) {
    std::ofstream file;
    file.open(path, std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "File could not be opened\n";
        return;
    }

    char padding[3] = { 0, 0, 0 }; // max padding size 3
    const int padding_size = ((4 - (width * 3) % 4) % 4); // rows byte count has to be divisable by 4 
    
    // File things, sizes in bytes
    const int file_header_size = 14;
    const int information_header_size = 40;
    const int file_size = file_header_size + information_header_size + this->colors.size() * 3 + padding_size * this->height;
    
    char file_header[file_header_size];

    // file type
    file_header[0] = 'B';
    file_header[1] = 'M';

    // file size
    file_header[2] = file_size;
    file_header[3] = file_size >> 8;
    file_header[4] = file_size >> 16;
    file_header[5] = file_size >> 24;

    // some reserves (not used)
    file_header[6] = 0;
    file_header[7] = 0;
    file_header[8] = 0;
    file_header[9] = 0;

    // pixel data offset (only 1 byte needed, 4 reserved)
    file_header[10] = file_header_size + information_header_size;
    file_header[11] = 0;
    file_header[12] = 0;
    file_header[13] = 0;    
    
    char information_header[information_header_size];

    // Header size
    information_header[0] = information_header_size;
    information_header[1] = 0;
    information_header[2] = 0;
    information_header[3] = 0;

    // image width
    information_header[4] = width;
    information_header[5] = width >> 8;
    information_header[6] = width >> 16;
    information_header[7] = width >> 24;

    // image heigth
    information_header[8] = height;
    information_header[9] = height >> 8;
    information_header[10] = height >> 16;
    information_header[11] = height >> 24;

    // planes
    information_header[12] = 1;
    information_header[13] = 0;
    
    // bit per pixel
    information_header[14] = 24;
    information_header[15] = 0;
    
    // compression of (no compression)
    // image
    information_header[16] = 0;
    information_header[17] = 0;
    information_header[18] = 0;
    information_header[19] = 0;
    // image size
    information_header[20] = 0;
    information_header[21] = 0;
    information_header[22] = 0;
    information_header[23] = 0;

    // pixels per meter (not specified)
    // X
    information_header[24] = 0;
    information_header[25] = 0;
    information_header[26] = 0;
    information_header[27] = 0;
    // Y
    information_header[28] = 0;
    information_header[29] = 0;
    information_header[30] = 0;
    information_header[31] = 0;

    // Color palette (not used)
    information_header[32] = 0;
    information_header[33] = 0;
    information_header[34] = 0;
    information_header[35] = 0;
    
    // Color important (not used)
    information_header[36] = 0;
    information_header[37] = 0;
    information_header[38] = 0;
    information_header[39] = 0;

    file.write(file_header, file_header_size);
    file.write(information_header, information_header_size);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Color color = getColor(x, y);
            char r = static_cast<char>(color.r * 255.0);
            char g = static_cast<char>(color.g * 255.0);
            char b = static_cast<char>(color.b * 255.0);
            
            char char_color[3] = {b, g, r}; // reserved because file format
            file.write(char_color, 3);
        }
        file.write(padding, padding_size);
    }
    file.close();

    std::cout << "File was created\n";
}
