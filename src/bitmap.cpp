// Inspiration from Aerideus (Youtube)

#include "point2d.hpp"
#include "bitmap.hpp"
#include <iostream>
#include <fstream>
#include <cmath>

Color::Color()
    : r(0), g(0), b(0)
{
}

Color::Color(double r, double g ,double b)
    : r(r), b(b), g(g)
{
}

Bitmap::Bitmap(int width, int height)
    : width(width), height(height), colors(std::vector<Color>(width * height))
{
}

Color Bitmap::GetColor(int width, int height)
{
    return colors[height * this->width + width];
}

void Bitmap::SetColor(int width, int height, const Color& color)
{ 
    colors[height * this->width + width].r = color.r;
    colors[height * this->width + width].g = color.g;
    colors[height * this->width + width].b = color.b;
}

void Bitmap::SetBlack(int width, int height)
{ 
    colors[height * this->width + width].r = 0.0;
    colors[height * this->width + width].g = 0.0;
    colors[height * this->width + width].b = 0.0;
}

void Bitmap::AddColor(int width, int height, const Color& color)
{ 
    colors[height * this->width + width].r += color.r;
    colors[height * this->width + width].g += color.g;
    colors[height * this->width + width].b += color.b;
}

void Bitmap::DrawLineSetColor(const point2d& point1, const point2d& point2, const Color& color)
{
    point2d cd1 = point2d(point1.x, point1.y);
    point2d cd2 = point2d(point2.x, point2.y);

    double dx = cd1.x - cd2.x;
    double dy = cd1.y - cd2.y;

    double k = dy / dx;
    double inv_k = 1.0 / k;

    if (-1 > k || k > 1){
        if (cd1.y > cd2.y){
            point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.y <= cd2.y){
            if (cd1.y >= 0 && cd1.y <= height && cd1.x >= 0 && cd1.x <= width){
                SetColor((int)cd1.x, (int)cd1.y, color);
            }
            cd1.y += 1;
            cd1.x += inv_k;
        }
    } 
    else{
        if (cd1.x > cd2.x){
            point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.x <= cd2.x){
            if (cd1.y >= 0 && cd1.y <= height && cd1.x >= 0 && cd1.x <= width){
                SetColor((int)cd1.x, (int)cd1.y, color);
            }
            cd1.x += 1;
            cd1.y += k;
        }   
    }
}

void Bitmap::DrawLineSetColor(const line_segment& line, const Color& color) {
    DrawLineSetColor(line.start, line.end, color);
}

void Bitmap::DrawLineAddColor(const point2d& point1, const point2d& point2, const Color& color)
{
    point2d cd1 = point2d(point1.x, point1.y);
    point2d cd2 = point2d(point2.x, point2.y);

    double dx = cd1.x - cd2.x;
    double dy = cd1.y - cd2.y;

    double k = dy / dx;
    double inv_k = 1.0 / k;

    if (-1 > k || k > 1){
        if (cd1.y > cd2.y){
            point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.y <= cd2.y){
            if (cd1.y >= 0 && cd1.y <= height && cd1.x >= 0 && cd1.x <= width){
                AddColor((int)cd1.x, (int)cd1.y, color);
            }
            cd1.y += 1;
            cd1.x += inv_k;
        }
    } 
    else{
        if (cd1.x > cd2.x){
            point2d temp = cd1;
            cd1 = cd2;
            cd2 = temp;
        }
        while (cd1.x <= cd2.x){
            if (cd1.y >= 0 && cd1.y <= height && cd1.x >= 0 && cd1.x <= width){
                AddColor((int)cd1.x, (int)cd1.y, color);
            }
            cd1.x += 1;
            cd1.y += k;
        }   
    }
}

void Bitmap::DrawLineAddColor(const line_segment& line, const Color& color) {
    DrawLineAddColor(line.start, line.end, color);
}
        
void Bitmap::DrawArcSetColor(const circular_arc& arc, const Color& color){
    double x = arc.radius;
    double y = 0.0;

    point2d arc_vector = arc.end - arc.start;
    
    std::cout << arc.start.x << ' ' << arc.start.y << ' ' << arc.end.x << ' ' << arc.end.y << ' ' << arc.center.x << ' ' << arc.center.y << ' ' << arc.radius << '\n';
    
    while ( y <= x ){
        double flipping_x = x;
        double flipping_y = y;
        point2d point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = y;
        flipping_y = x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }
        flipping_x = -y;
        flipping_y = x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = -x;
        flipping_y = y;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = -x;
        flipping_y = -y;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = -y;
        flipping_y = -x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }
        flipping_x = y;
        flipping_y = -x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = x;
        flipping_y = -y;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            SetColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }
        y += 1;
        double d = (x + 1.0 / 2.0) * (x + 1.0 / 2.0) + y * y;
        if (d > arc.radius*arc.radius){
            x -= 1;
        }
    }
}

void Bitmap::DrawArcAddColor(const circular_arc& arc, const Color& color){
    double x = arc.radius;
    double y = 0.0;

    point2d arc_vector = arc.end - arc.start;
        
    while ( y <= x ){
        double flipping_x = x;
        double flipping_y = y;
        point2d point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = y;
        flipping_y = x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }
        flipping_x = -y;
        flipping_y = x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = -x;
        flipping_y = y;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = -x;
        flipping_y = -y;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = -y;
        flipping_y = -x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }
        flipping_x = y;
        flipping_y = -x;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }

        flipping_x = x;
        flipping_y = -y;
        point_vector = point2d(flipping_x, flipping_y) + arc.center;
        if (cross(arc_vector, point_vector - arc.start) >= 0 && point_vector.y >= 0 && point_vector.y <= height && point_vector.x >= 0 && point_vector.x <= width){
            AddColor((int)(x + arc.center.x), (int)(y + arc.center.y), color);
        }
        y += 1;
        double d = (x + 1.0 / 2.0) * (x + 1.0 / 2.0) + y * y;
        if (d > arc.radius*arc.radius){
            x -= 1;
        }
    }
}

void Bitmap::Export(const char* path)
{
    std::ofstream file;
    file.open(path, std::ios::binary);

    if (!file.is_open()){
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

    for (int y = 0; y < height; y++){
        for (int x = 0; x < width; x++){
            Color color = GetColor(x, y);
            char r = static_cast<char>(color.r * 255.0);
            char g = static_cast<char>(color.g * 255.0);
            char b = static_cast<char>(color.b * 255.0);
            
            char char_color[3] = { b, g, r }; // reserved because file format
            file.write(char_color, 3);
        }
        file.write(padding, padding_size);
    }
    file.close();

    std::cout << "File was created\n";
}
