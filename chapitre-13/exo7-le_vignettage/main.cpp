#include <algorithm>
#include <iostream>

int main() {
    long long maximumSpeed;
    long long maximumClosure;
    long long closePerFrame;
    long long openPerFrame;
    long long framesPerSecond;
    int imageCount;
    if (!(std::cin >> maximumSpeed >> maximumClosure >> closePerFrame
          >> openPerFrame >> framesPerSecond >> imageCount)) {
        return 0;
    }

    long long closure = 0;
    long long maximumReached = 0;
    long long darkenedImages = 0;

    for (int i = 1; i <= imageCount; ++i) {
        long long speed;
        std::cin >> speed;
        const long long cappedSpeed = std::min(speed, maximumSpeed);
        const long long target = maximumClosure * cappedSpeed / maximumSpeed;

        if (target > closure) {
            closure = std::min(target, closure + closePerFrame);
        } else if (target < closure) {
            closure = std::max(target, closure - openPerFrame);
        }

        maximumReached = std::max(maximumReached, closure);
        darkenedImages += closure > 0;
        std::cout << i << ' ' << target << ' ' << closure << '\n';
    }

    const long long closingFrames =
        (maximumClosure + closePerFrame - 1) / closePerFrame;
    const long long openingFrames =
        (maximumClosure + openPerFrame - 1) / openPerFrame;
    const long long closingMs = closingFrames * 1000 / framesPerSecond;
    const long long openingMs = openingFrames * 1000 / framesPerSecond;

    std::cout << "FERMETURE " << closingFrames << " IMAGES "
              << closingMs << " MS\n";
    std::cout << "OUVERTURE " << openingFrames << " IMAGES "
              << openingMs << " MS\n";
    std::cout << "MAX " << maximumReached << " IMAGES_ASSOMBRIES "
              << darkenedImages << '\n';
}
