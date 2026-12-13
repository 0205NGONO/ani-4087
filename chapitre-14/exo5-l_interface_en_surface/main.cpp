#include <cmath>
#include <iostream>

int main() {
    long long panelX;
    long long panelY;
    long long panelZ;
    long long width;
    long long height;
    if (!(std::cin >> panelX >> panelY >> panelZ >> width >> height)) {
        return 0;
    }
    int pixelWidth;
    int pixelHeight;
    std::cin >> pixelWidth >> pixelHeight;
    int rayCount;
    std::cin >> rayCount;
    int touches = 0;

    for (int i = 1; i <= rayCount; ++i) {
        long long ox, oy, oz, dx, dy, dz;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;
        if (oz <= panelZ) {
            std::cout << i << " DOS\n";
        } else if (dz == 0) {
            std::cout << i << " PARALLELE\n";
        } else if (dz > 0) {
            std::cout << i << " OPPOSE\n";
        } else {
            const double t = static_cast<double>(panelZ - oz) / dz;
            const double x = ox + t * dx;
            const double y = oy + t * dy;
            const double u = (x - (panelX - static_cast<double>(width) / 2.0))
                             / width;
            const double v = ((panelY + static_cast<double>(height) / 2.0) - y)
                             / height;
            if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
                std::cout << i << " HORS\n";
            } else {
                const int column = static_cast<int>(std::floor(u * pixelWidth));
                const int line = static_cast<int>(std::floor(v * pixelHeight));
                ++touches;
                std::cout << i << " PIXEL " << column << ' ' << line << '\n';
            }
        }
    }
    std::cout << "TOUCHES " << touches << " SUR " << rayCount << '\n';
}
