#include <cstdlib>
#include <iostream>

int main() {
    long long speed;
    long long maximumStep;
    long long replacementStep;
    int imageCount;
    if (!(std::cin >> speed >> maximumStep >> replacementStep)) {
        return 0;
    }

    long long previousTime;
    if (!(std::cin >> previousTime >> imageCount)) {
        return 0;
    }
    if (imageCount == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    long long unboundedDistance = 0;
    long long boundedDistance = 0;
    long long unboundedJump = 0;
    long long boundedJump = 0;
    int unboundedImage = 0;
    int boundedImage = 0;
    int replacements = 0;

    for (int i = 1; i <= imageCount; ++i) {
        long long time;
        int pushed;
        std::cin >> time >> pushed;

        const long long step = time - previousTime;
        const bool replaced = step < 0 || step > maximumStep;
        const long long boundedStep = replaced ? replacementStep : step;
        replacements += replaced;

        const long long unboundedDisplacement = speed * step * pushed;
        const long long boundedDisplacement = speed * boundedStep * pushed;
        unboundedDistance += unboundedDisplacement;
        boundedDistance += boundedDisplacement;

        const long long unboundedMagnitude = std::llabs(unboundedDisplacement);
        const long long boundedMagnitude = std::llabs(boundedDisplacement);
        if (unboundedMagnitude > unboundedJump) {
            unboundedJump = unboundedMagnitude;
            unboundedImage = i;
        }
        if (boundedMagnitude > boundedJump) {
            boundedJump = boundedMagnitude;
            boundedImage = i;
        }

        previousTime = time;
    }

    std::cout << "SANS_BORNE DISTANCE " << unboundedDistance << " SAUT "
              << unboundedJump << " IMAGE ";
    if (unboundedJump == 0) std::cout << "AUCUNE\n";
    else std::cout << unboundedImage << '\n';

    std::cout << "AVEC_BORNE DISTANCE " << boundedDistance << " SAUT "
              << boundedJump << " IMAGE ";
    if (boundedJump == 0) std::cout << "AUCUNE\n";
    else std::cout << boundedImage << '\n';

    std::cout << "REMPLACES " << replacements << '\n';
}
