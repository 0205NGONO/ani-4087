#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <utility>

int main() {
    constexpr double pi = 3.14159265358979323846;
    double headX, headY, headZ;
    double sourceX, sourceY, sourceZ;
    std::string mode;
    int count;
    if (!(std::cin >> headX >> headY >> headZ
          >> sourceX >> sourceY >> sourceZ >> mode >> count)) {
        return 0;
    }
    headX /= 100.0;
    headY /= 100.0;
    headZ /= 100.0;
    sourceX /= 100.0;
    sourceY /= 100.0;
    sourceZ /= 100.0;

    const double vx = sourceX - headX;
    const double vy = sourceY - headY;
    const double vz = sourceZ - headZ;
    const double distance = std::sqrt(vx * vx + vy * vy + vz * vz);
    std::set<std::pair<long long, long long>> roundedPairs;

    int firstYaw = 0;
    bool haveFirst = false;
    std::cout << std::fixed << std::setprecision(3);
    for (int i = 0; i < count; ++i) {
        int readYaw;
        std::cin >> readYaw;
        if (!haveFirst) {
            firstYaw = readYaw;
            haveFirst = true;
        }
        const int usedYaw = mode == "FIGEE" ? firstYaw : readYaw;
        const double radians = usedYaw * pi / 180.0;
        double leftGain = 1.0;
        double rightGain = 1.0;
        if (distance == 0.0) {
            leftGain = 1.0;
            rightGain = 1.0;
        } else {
            const double rightX = std::cos(radians);
            const double rightZ = -std::sin(radians);
            const double c = (vx * rightX + vz * rightZ) / distance;
            const double attenuation = distance > 1.0 ? 1.0 / distance : 1.0;
            leftGain = attenuation * (1.0 - c) / 2.0;
            rightGain = attenuation * (1.0 + c) / 2.0;
        }
        const long long leftMilli = llround(leftGain * 1000.0);
        const long long rightMilli = llround(rightGain * 1000.0);
        roundedPairs.insert({leftMilli, rightMilli});
        const char* side = rightGain > 1.3 * leftGain ? "DROITE"
                         : leftGain > 1.3 * rightGain ? "GAUCHE"
                                                      : "INCERTAIN";
        std::cout << readYaw << ' ' << leftMilli / 1000.0 << ' '
                  << rightMilli / 1000.0 << ' ' << side << '\n';
    }
    std::cout << "DIFFERENTES " << roundedPairs.size() << '\n';
}
