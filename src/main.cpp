#include "bitmap.hpp"
#include "point2d.hpp"
#include "geometry.hpp"
#include <fstream>
#include <iostream>

int main(){
    const int width = 1200;
    const int height = 960;
    
    Bitmap bitmap(width, height);

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            // bitmap.setColor(x, y, Color((double)x / (double)width, 1.0 - ((double)x / (double)width), (double)y / (double)height));
            bitmap.setColor(x, y, Color(0.2 + 0.8 * x / width, double(y) / height, 1.0 - 0.8 * x / width));
        }
    }
    
    Point2d cd1 = Point2d(1, 1);
    Point2d cd2 = Point2d(50, 80);
    
    std::ifstream fin("../run/test-geometry.txt");
    double temp;
    fin >> temp >> temp;
    
    std::string geometry;
    while (fin >> geometry) {
        if (geometry == "line") {
            double x1, y1, x2, y2;
            fin >> x1 >> y1 >> x2 >> y2;
            
            bitmap.drawLineSetColor(Point2d{x1, y1}, Point2d{x2, y2}, Color(0.0, 0.0, 0.0));
        } else if (geometry == "arc") {
            double x1, y1, x2, y2, d;
            fin >> x1 >> y1 >> x2 >> y2 >> d;
            
            bitmap.drawArcSetColor(CircularArc{x1, y1, x2, y2, d}, Color(0.0, 0.0, 0.0));
        } else {
            std::cerr << "Geometry doesn't work :3 (miau) \n";
            return 0;
        }
    }
    
    // bitmap.DrawLineSetColor(cd1, cd2, Color(0.0, 0.0, 0.0));

    bitmap.save("../run/Bitmap.bmp");
    return 0;
}
