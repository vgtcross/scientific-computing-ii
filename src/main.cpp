#include "bitmap.hpp"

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

    bitmap.DrawLineSetColor(cd1, cd2, Color(0.0, 0.0, 0.0));

    bitmap.Export("../run/Bitmap.bmp");
    return 0;
}
