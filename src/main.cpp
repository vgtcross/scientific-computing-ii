#include "bitmap.hpp"
#include "point2d.hpp"
#include "geometry.hpp"
#include <fstream>
#include <iostream>

int main() {
    const int width = 1200;
    const int height = 960;
    
    Bitmap bitmap(width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // bitmap.setColor(x, y, Color((double)x / (double)width, 1.0 - ((double)x / (double)width), (double)y / (double)height));
            // bitmap.setColor(x, y, Color(0.2 + 0.8 * x / width, double(y) / height, 1.0 - 0.8 * x / width));
            bitmap.setColor(x, y, Color(0.0, 0.0, 0.0));
            
        }
    }
    
    std::ifstream fin("../run/test-geometry.txt");
    double temp;
    fin >> temp >> temp;
    
    std::string geometry;
    
    std::vector<LineSegment> lines;
    std::vector<CircularArc> arcs;
    
    while (fin >> geometry) {
        if (geometry == "line") {
            double x1, y1, x2, y2;
            fin >> x1 >> y1 >> x2 >> y2;
            
            lines.push_back(LineSegment(Point2d(x1, y1), Point2d(x2, y2)));
            bitmap.drawLineSetColor(lines.back(), Color(0.0, 1.0, 0.0));
        } else if (geometry == "arc") {
            double x1, y1, x2, y2, d;
            fin >> x1 >> y1 >> x2 >> y2 >> d;
            
            arcs.push_back(CircularArc{x1, y1, x2, y2, d});
            bitmap.drawArcSetColor(arcs.back(), Color(0.0, 1.0, 0.0));
        } else {
            std::cerr << "Geometry doesn't work :3\n";
            return 0;
        }
    }
    
    Ray ray(Point2d(159.9, 0), Point2d(0, 1), 670, 1);
    
    for (int i = 0; i < 1000; ++i) {
        double t = std::numeric_limits<double>::infinity();
        Point2d newDirection;
        
        for (LineSegment& line : lines) {
            double t_opt = intersect(ray, line);
            if (t_opt < t && t_opt != std::numeric_limits<double>::infinity()) {
                t = t_opt;
                newDirection = mirrorDirectionOverTangentVector(ray, normalize(line.end - line.start));
            }
        }
        
        for (CircularArc& arc : arcs) {
            double t_opt = intersect(ray, arc);
            if (t_opt < t && t_opt != std::numeric_limits<double>::infinity()) {
                t = t_opt;
                newDirection = mirrorDirectionOverNormalVector(ray, normalize(target(ray, t) - arc.center));
            }
        }
        
        if (t != std::numeric_limits<double>::infinity()) {
            std::cout << target(ray, t).x << ' ' << target(ray, t).y << std::endl;
            bitmap.drawLineSetColor(lineToTarget(ray, t), wavelengthToRGB(ray.wavelength));
            ray = Ray(target(ray, t), newDirection, ray.wavelength, ray.intensity);
        } else {
            bitmap.drawLineSetColor(lineToTarget(ray, 1000), wavelengthToRGB(ray.wavelength));
            break;
        }
    }
    
    bitmap.save("../run/Bitmap.bmp");
    return 0;
}
