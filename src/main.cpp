#include "bitmap.hpp"
#include "point2d.hpp"
#include "geometry.hpp"
#include <fstream>
#include <iostream>

int main(){
    const int width = 120;
    const int height = 100;
    
    Bitmap bitmap(width, height);

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            bitmap.SetColor(x, y, Color((double)x / (double)width, 1.0 - ((double)x / (double)width), (double)y / (double)height));
        }
    }
    
    point2d cd1 = point2d(1, 1);
    point2d cd2 = point2d(50, 80);
    
    std::ifstream fin("../run/test-geometry.txt");
    double temp;
    fin >> temp >> temp;
    
    std::string geometry;
    while (fin >> geometry) {
        if (geometry == "line") {
            double x1, y1, x2, y2;
            fin >> x1 >> y1 >> x2 >> y2;
            
            bitmap.DrawLineSetColor(point2d{x1, y1}, point2d{x2, y2}, Color(0.0, 0.0, 0.0));
        } else if (geometry == "arc") {
            double x1, y1, x2, y2, d;
            fin >> x1 >> y1 >> x2 >> y2 >> d;
            
            bitmap.DrawArcSetColor(circular_arc{x1, y1, x2, y2, d}, Color(0.0, 0.0, 0.0));
        } else {
            std::cout << "geometry doesn't work :(\n";
            return 0;
        }
    }
    
    // bitmap.DrawLineSetColor(cd1, cd2, Color(0.0, 0.0, 0.0));

    bitmap.Export("../run/Bitmap-hieno.bmp");
    return 0;
}
