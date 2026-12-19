#include "bitmap.hpp"
#include "point2d.hpp"
#include "geometry.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    std::string filename(argv[1]);
    
    if (filename.size() < 3 || filename.substr(filename.size()-3) != ".in") {
        std::cout << "The input file should be a .in file.";
        return 0;
    }
    
    int width;
    int height;

    std::ifstream fin("../run/" + filename);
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
    
    std::vector<LineSegment> lines;
    std::vector<CircularArc> arcs;
    std::vector<Ray> rays;
    
    while (fin >> geometry) {
        if (geometry == "lightsource") {
            std::string substance;
            fin >> substance;
            
            double x1, y1, x2, y2;
            fin >> x1 >> y1 >> x2 >> y2;
            
            std::string color;
            fin >> color;
            
            int numberOfRays;
            fin >> numberOfRays;
            
            double brightness;
            fin >> brightness;
            
            Point2d a(x1, y1), b(x2, y2);
            Point2d rayDirection = rotate90ccw(normalize(a - b));
            Point2d step = (b - a) / (numberOfRays - 1);
            
            double intensity = brightness * std::max(norm(b - a), 1.0) / numberOfRays;
            if (color == "white") intensity /= 20;
            
            for (int i = 0; i < numberOfRays; ++i) {
                if (color == "white") {
                    for (int j = 380; j <= 720; ++j) {
                        rays.push_back(Ray(a + i*step, rayDirection, j, intensity, Substance(substance).index));
                    }
                } else {
                    rays.push_back(Ray(a + i*step, rayDirection, std::stod(color), intensity, Substance(substance).index));
                }
            }
        } else {
            std::string insideSubstance;
            std::string outsideSubstance;
            fin >> insideSubstance >> outsideSubstance;
            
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
    }
    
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
    
    filename = filename.substr(0, filename.size()-3);
    filename += "-out.bmp";
    bitmap.save("../run/" + filename);
    return 0;
}
