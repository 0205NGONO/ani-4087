#include <cstdlib>
#include <iostream>

int main() {
    long long threshold;
    long long stepAngle;
    int imageCount;
    if (!(std::cin >> threshold >> stepAngle >> imageCount)) {
        return 0;
    }
    if (imageCount == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool armed = false;
    long long cumulativeYaw = 0;
    int turns = 0;
    int turnsWithoutArming = 0;

    for (int i = 1; i <= imageCount; ++i) {
        long long axis;
        std::cin >> axis;
        const long long magnitude = std::llabs(axis);
        long long pivot = 0;

        if (magnitude > threshold) {
            ++turnsWithoutArming;
        }

        if (!armed && magnitude > threshold) {
            pivot = axis > 0 ? stepAngle : -stepAngle;
            armed = true;
            ++turns;
        } else if (armed && 2 * magnitude < threshold) {
            armed = false;
        }

        cumulativeYaw += pivot;
        const long long displayedYaw = (cumulativeYaw % 360 + 360) % 360;
        std::cout << i << ' ' << pivot << ' ' << displayedYaw << '\n';
    }

    std::cout << "CRANS " << turns << " SANS_ARMEMENT "
              << turnsWithoutArming << '\n';
}
