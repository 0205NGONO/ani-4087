#include <cstdlib>
#include <iostream>

namespace {
int positiveModulo(int value, int modulus) {
    value %= modulus;
    return value < 0 ? value + modulus : value;
}

void rotate(int a, int b, int k, int& x, int& z) {
    k = positiveModulo(k, 4);
    if (k == 0) { x = a; z = b; }
    else if (k == 1) { x = b; z = -a; }
    else if (k == 2) { x = -a; z = -b; }
    else { x = -b; z = a; }
}
}

int main() {
    int worldX, worldZ, bodyDX, bodyDZ, headDX, headDZ, handDX, handDZ;
    if (!(std::cin >> worldX >> worldZ >> bodyDX >> bodyDZ
          >> headDX >> headDZ >> handDX >> handDZ)) {
        return 0;
    }
    int imageCount;
    std::cin >> imageCount;
    int counts[4] = {};

    for (int image = 1; image <= imageCount; ++image) {
        int headX, headZ, headYaw, handX, handZ, handYaw;
        std::cin >> headX >> headZ >> headYaw >> handX >> handZ >> handYaw;
        headYaw = positiveModulo(headYaw, 4);
        handYaw = positiveModulo(handYaw, 4);

        int positions[4][2];
        positions[0][0] = worldX;
        positions[0][1] = worldZ;
        positions[1][0] = headX + bodyDX;
        positions[1][1] = headZ + bodyDZ;

        int rotatedHandX, rotatedHandZ;
        rotate(handDX, handDZ, handYaw, rotatedHandX, rotatedHandZ);
        positions[2][0] = handX + rotatedHandX;
        positions[2][1] = handZ + rotatedHandZ;

        int rotatedHeadX, rotatedHeadZ;
        rotate(headDX, headDZ, headYaw, rotatedHeadX, rotatedHeadZ);
        positions[3][0] = headX + rotatedHeadX;
        positions[3][1] = headZ + rotatedHeadZ;

        const int forwardX[4] = {0, -1, 0, 1};
        const int forwardZ[4] = {-1, 0, 1, 0};
        const int rightX[4] = {1, 0, -1, 0};
        const int rightZ[4] = {0, -1, 0, 1};
        const char* names[4] = {"MONDE", "CORPS", "MAIN", "TETE"};

        for (int a = 0; a < 4; ++a) {
            const int vx = positions[a][0] - headX;
            const int vz = positions[a][1] - headZ;
            const int forward = vx * forwardX[headYaw] + vz * forwardZ[headYaw];
            const int right = vx * rightX[headYaw] + vz * rightZ[headYaw];
            const bool visible = forward > 0 && std::abs(right) <= forward;
            if (visible) ++counts[a];
            std::cout << image << ' ' << names[a] << ' '
                      << positions[a][0] << ' ' << positions[a][1] << ' '
                      << (visible ? "VU" : "HORS") << '\n';
        }
    }
    std::cout << "VU MONDE " << counts[0] << " CORPS " << counts[1]
              << " MAIN " << counts[2] << " TETE " << counts[3] << '\n';
}
