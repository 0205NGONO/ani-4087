#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    constexpr double pi = 3.14159265358979323846;
    long long pixelCount;
    long long fieldDegrees;
    long long panelX;
    long long panelZ;
    long long normalX;
    long long normalZ;
    long long letterHeight;
    if (!(std::cin >> pixelCount >> fieldDegrees >> panelX >> panelZ
          >> normalX >> normalZ >> letterHeight)) {
        return 0;
    }
    const double density = static_cast<double>(pixelCount) / fieldDegrees;
    int positionCount;
    std::cin >> positionCount;
    int readable = 0;
    double maximumDistance = -1.0;
    std::cout << std::fixed << std::setprecision(1);

    for (int i = 1; i <= positionCount; ++i) {
        long long x;
        long long z;
        std::cin >> x >> z;
        const long long vx = x - panelX;
        const long long vz = z - panelZ;
        const long long facing = vx * normalX + vz * normalZ;
        if (facing <= 0) {
            std::cout << i << " DOS\n";
            continue;
        }
        const long long squared = vx * vx + vz * vz;
        if (squared < 250000) {
            std::cout << i << " TROP_PRES\n";
            continue;
        }
        const double distance = std::sqrt(static_cast<double>(squared));
        maximumDistance = std::max(maximumDistance, distance);
        const double angle = 2.0 * std::atan(static_cast<double>(letterHeight) /
                                              (2.0 * distance)) * 180.0 / pi;
        const double pixels = angle * density;
        const char* verdict = pixels < 12.0 ? "ILLISIBLE"
                             : pixels < 20.0 ? "PENIBLE"
                                             : "LISIBLE";
        if (pixels >= 20.0) ++readable;
        const long long roundedDistance = llround(distance);
        std::cout << i << ' ' << roundedDistance << ' ' << pixels << ' '
                  << verdict << '\n';
    }

    std::cout << "LISIBLE " << readable << " SUR " << positionCount << '\n';
    if (maximumDistance < 0.0) {
        std::cout << "HAUTEUR_MIN AUCUNE\n";
    } else {
        const double minimumAngle = 20.0 / density * pi / 180.0;
        const long long minimumHeight =
            static_cast<long long>(std::ceil(2.0 * maximumDistance *
                                             std::tan(minimumAngle / 2.0)));
        std::cout << "HAUTEUR_MIN " << minimumHeight << '\n';
    }
}
