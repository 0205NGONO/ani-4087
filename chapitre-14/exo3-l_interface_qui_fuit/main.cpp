#include <cstdlib>
#include <iostream>

int main() {
    int offset;
    int tolerance;
    int attempts;
    if (!(std::cin >> offset >> tolerance >> attempts)) {
        return 0;
    }
    int worldYaw = 0;
    int headYaw = 0;
    int worldGap = offset;
    int headGap = offset;
    int worldRead = -1;
    int headRead = -1;

    for (int attempt = 0; attempt <= attempts; ++attempt) {
        if (worldRead < 0 && std::abs(worldGap) <= tolerance) worldRead = attempt;
        if (headRead < 0 && std::abs(headGap) <= tolerance) headRead = attempt;
        std::cout << attempt << ' ' << worldYaw << ' ' << worldGap << ' '
                  << headYaw << ' ' << headGap << '\n';
        if (attempt == attempts) break;

        int worldStep = worldGap / 2;
        if (worldStep == 0 && worldGap != 0) worldStep = worldGap > 0 ? 1 : -1;
        worldYaw += worldStep;
        worldGap = offset - worldYaw;

        int headStep = headGap / 2;
        if (headStep == 0 && headGap != 0) headStep = headGap > 0 ? 1 : -1;
        headYaw += headStep;
        headGap = offset;
    }

    if (worldRead >= 0) std::cout << "MONDE LU " << worldRead << '\n';
    else std::cout << "MONDE JAMAIS\n";
    if (headRead >= 0) std::cout << "TETE LU " << headRead << '\n';
    else std::cout << "TETE JAMAIS\n";
}
