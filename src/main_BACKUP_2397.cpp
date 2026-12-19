#include "bitmap.hpp"
#include "point2d.hpp"
#include "geometry.hpp"
#include <fstream>
#include <iostream>

int main() {
    int width;    
    int height;

    std::ifstream fin("../run/test-geometry.txt");
    fin >> width >> height;
    
    Bitmap bitmap(width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // bitmap.setColor(x, y, Color((double)x / (double)width, 1.0 - ((double)x / (double)width), (double)y / (double)height));
            // bitmap.setColor(x, y, Color(0.2 + 0.8 * x / width, double(y) / height, 1.0 - 0.8 * x / width));
            bitmap.setColor(x, y, Color(0.0, 0.0, 0.0));
        }
    }

    std::vector<Substance> substances;
    substances.push_back(Substance("vacuum"));
    substances.push_back(Substance("air"));
    substances.push_back(Substance("diamond"));
    substances.push_back(Substance("quartz-glass"));
    substances.push_back(Substance("soda-lime-glass"));
    substances.push_back(Substance("water"));
    
    std::string geometry;
    std::string insideSubstance;
    std::string outsideSubstance;
    
    std::vector<LineSegment> lines;
    std::vector<CircularArc> arcs;
    
    while (fin >> geometry) {
        fin >> insideSubstance;
        fin >> outsideSubstance;
        
        int substanceSum = 0;

        if (insideSubstance != outsideSubstance)
        {
            if (insideSubstance == "air" || outsideSubstance == "air") substanceSum += 1;
            if (insideSubstance == "diamond" || outsideSubstance == "diamond") substanceSum += 2;
            if (insideSubstance == "quartz-glass" || outsideSubstance == "quartz-glass") substanceSum += 3;
            if (insideSubstance == "soda-lime-glass" || outsideSubstance == "soda-lime-glass") substanceSum += 4;
            if (insideSubstance == "water" || outsideSubstance == "water") substanceSum += 5;
        }

        if (geometry == "line") {

            double x1, y1, x2, y2;
            fin >> x1 >> y1 >> x2 >> y2;
            
            lines.push_back(LineSegment(Point2d(x1, y1), Point2d(x2, y2), substanceSum));
            bitmap.drawLineSetColor(lines.back(), Color(0.5, 0.5, 0.5));
        } else if (geometry == "arc") {
            double x1, y1, x2, y2, d;
            fin >> x1 >> y1 >> x2 >> y2 >> d;
            
            arcs.push_back(CircularArc{x1, y1, x2, y2, d, substanceSum});
            bitmap.drawArcSetColor(arcs.back(), Color(0.5, 0.5, 0.5));
        } else {
            std::cerr << "Geometry doesn't work :3\n";
            return 0;
        }
    }
    
    std::vector<Ray> rays;
<<<<<<< HEAD

    rays.push_back(Ray(Point2d(5, 200), Point2d(1.0, 0.0), 670, 0.25, 1));
    rays.push_back(Ray(Point2d(5, 300), Point2d(1.0, 0.0), 640, 0.25, 1));
    rays.push_back(Ray(Point2d(5, 400), Point2d(1.0, 0.0), 610, 0.25, 1));
    rays.push_back(Ray(Point2d(5, 500), Point2d(1.0, 0.0), 580, 0.25, 1));
    rays.push_back(Ray(Point2d(605, 500), Point2d(-0.707, 0.707), 580, 0.25, 1));
=======
    
    for (int i = 0; i < 1000; ++i) {
        rays.push_back(Ray(Point2d(5, 400), Point2d(1.0, 0.0), 380 + 0.3*i, 0.002, 1));
    }
    // rays.push_back(Ray(Point2d(5, 200), Point2d(1.0, 0.0), 670, 1, 1));
    // rays.push_back(Ray(Point2d(5, 300), Point2d(1.0, 0.0), 640, 1, 1));
    // rays.push_back(Ray(Point2d(5, 400), Point2d(1.0, 0.0), 610, 1, 1));
    // rays.push_back(Ray(Point2d(5, 500), Point2d(1.0, 0.0), 580, 1, 1));
>>>>>>> a5beb34 (Fixed stuff about colors)
    
    for (int rayIndex = 0; rayIndex < rays.size(); rayIndex++) {
        Ray ray = rays[rayIndex];
        if (ray.intensity < 1e-6) continue;
        for (int i = 0; i < 1000; ++i) {
            double t = std::numeric_limits<double>::infinity();
            Point2d newDirection;

            LineSegment lineHit;
            CircularArc arcHit;
            bool hitLine;
            

            for (LineSegment& line : lines) {
                double t_opt = intersect(ray, line);
                if (t_opt < t && t_opt != std::numeric_limits<double>::infinity()) {
                    t = t_opt;
                    hitLine = true;
                    lineHit = line;
                }
            }
            
            for (CircularArc& arc : arcs) {
                double t_opt = intersect(ray, arc);
                if (t_opt < t && t_opt != std::numeric_limits<double>::infinity()) {
                    t = t_opt;
                    hitLine = false;
                    arcHit = arc;
                }
            }
            
            if (t != std::numeric_limits<double>::infinity()) {
                bitmap.drawLineAddColor(lineToTarget(ray, t), ray.intensity * wavelengthToRGB(ray.wavelength));
                if (hitLine) {
                    Point2d normalVector = cross(lineHit.end - lineHit.start, ray.direction) > 0 ? rotate90ccw(normalize(lineHit.end - lineHit.start)) : -rotate90ccw(normalize(lineHit.end - lineHit.start));
                    ray.updateOnCollision(substances[ray.currentSubstance], substances[std::abs(lineHit.substanceSum - ray.currentSubstance)], t, normalVector, rays);
                } else {
                    ray.updateOnCollision(substances[ray.currentSubstance], substances[std::abs(arcHit.substanceSum - ray.currentSubstance)], t, normalize(target(ray, t) - arcHit.center), rays);
                }
                
            } else {
                bitmap.drawLineAddColor(lineToTarget(ray, 2000), ray.intensity * wavelengthToRGB(ray.wavelength));
                break;
            }
        }
    }

    bitmap.save("../run/Bitmap.bmp");
    return 0;
}
