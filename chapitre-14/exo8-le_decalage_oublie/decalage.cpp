#include <cmath>
#include <cstdlib>
#include <iostream>

int positiveModulo(int value, int modulus) {
    value %= modulus;
    return value < 0 ? value + modulus : value;
}

int main() {
    long long sourceX, sourceZ;
    int count;
    if (!(std::cin >> sourceX >> sourceZ >> count)) {
        return 0;
    }
    long long offsetX = 0;
    long long offsetZ = 0;
    int maximumGap = 0;

    for (int image = 1; image <= count; ++image) {
        long long headX, headZ;
        int yaw;
        long long moveX, moveZ;
        std::cin >> headX >> headZ >> yaw >> moveX >> moveZ;
        offsetX += moveX;
        offsetZ += moveZ;
        yaw = positiveModulo(yaw, 4);
        const int rightX[4] = {1, 0, -1, 0};
        const int rightZ[4] = {0, -1, 0, 1};

        long long withX = headX + offsetX;
        long long withZ = headZ + offsetZ;
        long long withVX = sourceX - withX;
        long long withVZ = sourceZ - withZ;
        long long withDistanceSquared = withVX * withVX + withVZ * withVZ;
        long long withDistance = std::sqrt(static_cast<double>(withDistanceSquared));
        long long withRight = withVX * rightX[yaw] + withVZ * rightZ[yaw];

        long long withoutVX = sourceX - headX;
        long long withoutVZ = sourceZ - headZ;
        long long withoutDistanceSquared = withoutVX * withoutVX + withoutVZ * withoutVZ;
        long long withoutDistance = std::sqrt(static_cast<double>(withoutDistanceSquared));
        long long withoutRight = withoutVX * rightX[yaw] + withoutVZ * rightZ[yaw];

        const char* withSide = withRight > 0 ? "DROITE"
                             : withRight < 0 ? "GAUCHE" : "AXE";
        const char* withoutSide = withoutRight > 0 ? "DROITE"
                                : withoutRight < 0 ? "GAUCHE" : "AXE";
        std::cout << image << " AVEC " << withDistance << ' ' << withSide
                  << " SANS " << withoutDistance << ' ' << withoutSide << '\n';
        maximumGap = std::max(maximumGap,
                              static_cast<int>(std::abs(withDistance - withoutDistance)));
    }
    std::cout << "ECART_MAX " << maximumGap << '\n';
}
