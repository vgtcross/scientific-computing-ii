// Inspiration from Aerideus (Youtube)
#pragma once

#include <vector>
#include "geometry.hpp" 

struct Color{
    double r, g, b;

    Color();
    Color(double r, double g, double b);
};

class Bitmap{
    public:
        int width, height;

        Bitmap(int width, int height);

        Color GetColor(int width, int height);
        
        void SetColor(int width, int height, const Color& color);

        void SetBlack(int width, int height);

        void AddColor(int width, int height, const Color& color);
        
        void DrawLineAddColor(const point2d& point1, const point2d& point2, const Color& color);

        void DrawLineAddColor(const line_segment& line, const Color& color);

        void DrawLineSetColor(const point2d& point1, const point2d& point2, const Color& color);
        
        void DrawLineSetColor(const line_segment& line, const Color& color);
        
        void DrawArcAddColor(const circular_arc& arc, const Color& color);
        
        void DrawArcSetColor(const circular_arc& arc, const Color& color);

        void Export(const char* path);

    private:
        std::vector<Color> colors;
};
