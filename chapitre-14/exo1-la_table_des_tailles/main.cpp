#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    constexpr double pi = 3.14159265358979323846;
    long long pixelCount;
    long long fieldDegrees;
    if (!(std::cin >> pixelCount >> fieldDegrees)) {
        return 0;
    }
    const double density = static_cast<double>(pixelCount) / fieldDegrees;

    int letterCount;
    std::cin >> letterCount;
    int readable = 0;
    std::cout << std::fixed << std::setprecision(1);
    for (int i = 0; i < letterCount; ++i) {
        long long height;
        long long distance;
        std::cin >> height >> distance;
        const double angle = 2.0 * std::atan(static_cast<double>(height) /
                                              (2.0 * distance)) * 180.0 / pi;
        const double pixels = angle * density;
        const char* verdict = pixels < 12.0 ? "ILLISIBLE"
                             : pixels < 20.0 ? "PENIBLE"
                                             : "LISIBLE";
        if (pixels >= 20.0) ++readable;
        const double minimumAngle = 20.0 / density * pi / 180.0;
        const long long minimumHeight =
            static_cast<long long>(std::ceil(2.0 * distance *
                                             std::tan(minimumAngle / 2.0)));
        std::cout << height << ' ' << distance << ' ' << pixels << ' '
                  << verdict << ' ' << minimumHeight << '\n';
    }
    std::cout << "LISIBLES " << readable << " SUR " << letterCount << '\n';
}
