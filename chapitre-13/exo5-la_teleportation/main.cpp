#include <iostream>

int main() {
    long long roomLimit;
    long long positionX;
    long long positionZ;
    int imageCount;
    if (!(std::cin >> roomLimit >> positionX >> positionZ >> imageCount)) {
        return 0;
    }

    bool triggerWasHeld = false;
    bool lastAimIsValid = false;
    long long lastAimX = 0;
    long long lastAimZ = 0;
    int jumps = 0;

    for (int i = 1; i <= imageCount; ++i) {
        int trigger;
        long long originX;
        long long originY;
        long long originZ;
        long long directionX;
        long long directionY;
        long long directionZ;
        std::cin >> trigger >> originX >> originY >> originZ
                 >> directionX >> directionY >> directionZ;

        if (trigger == 1) {
            if (directionY < 0) {
                lastAimX = originX + directionX * originY / (-directionY);
                lastAimZ = originZ + directionZ * originY / (-directionY);
                lastAimIsValid = lastAimX >= -roomLimit
                    && lastAimX <= roomLimit
                    && lastAimZ >= -roomLimit
                    && lastAimZ <= roomLimit;
            } else {
                lastAimIsValid = false;
            }

            if (lastAimIsValid) {
                std::cout << i << " VISE " << lastAimX << ' '
                          << lastAimZ << '\n';
            } else {
                std::cout << i << " VISE HORS\n";
            }
        } else if (triggerWasHeld) {
            if (lastAimIsValid) {
                positionX = lastAimX;
                positionZ = lastAimZ;
                ++jumps;
                std::cout << i << " SAUT " << positionX << ' '
                          << positionZ << '\n';
            } else {
                std::cout << i << " ANNULE\n";
            }
        }

        triggerWasHeld = trigger == 1;
    }

    std::cout << "POSITION " << positionX << ' ' << positionZ << '\n';
    std::cout << "SAUTS " << jumps << '\n';
}
