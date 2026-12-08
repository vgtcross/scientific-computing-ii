// Inspiration from Aerideus (Youtube)

#include <vector>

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

        void Export(const char* path);

    private:
        std::vector<Color> colors;
};


