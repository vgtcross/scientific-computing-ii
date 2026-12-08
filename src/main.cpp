#include "bitmap.hpp"

int main(){
    const int width = 120;
    const int height = 100;
    
    Bitmap bitmap(width, height);

    for (int y; y < height; y++){
        for (int x; x < width; x++){
            bitmap.SetColor(x, y, Color((double)x / (double)width, 1.0 - ((double)x / (double)width), (double)y / (double)height));
        }
    }

    bitmap.Export("../run/Bitmap.bmp");
    return 0;
}

