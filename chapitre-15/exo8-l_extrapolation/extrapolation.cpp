#include <algorithm>
#include <cmath>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long bound = 0;
    long long disappearDelay = 0;
    long long halfWidth = 0;
    if (!(std::cin >> bound >> disappearDelay >> halfWidth)) {
        return 0;
    }
    long long t1 = 0;
    long long x1 = 0;
    long long t2 = 0;
    long long x2 = 0;
    std::cin >> t1 >> x1 >> t2 >> x2;

    const double velocity =
        static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    int instantCount = 0;
    std::cin >> instantCount;
    long long outsideSans = 0;
    long long outsideAvec = 0;

    for (int i = 0; i < instantCount; ++i) {
        long long u = 0;
        std::cin >> u;
        const long long silence = u - t2;

        const long long sans = std::llround(
            static_cast<double>(x2) + velocity * static_cast<double>(silence));
        const bool sansOutside = std::llabs(sans) > halfWidth;
        if (sansOutside) {
            ++outsideSans;
        }

        std::cout << u << " SANS " << sans << ' '
                  << (sansOutside ? "DEHORS" : "DEDANS") << " AVEC ";
        if (silence > disappearDelay) {
            std::cout << "ABSENT\n";
        } else {
            const long long capped = std::min(silence, bound);
            const long long avec = std::llround(static_cast<double>(x2) +
                                                velocity * capped);
            const bool avecOutside = std::llabs(avec) > halfWidth;
            if (avecOutside) {
                ++outsideAvec;
            }
            std::cout << avec << ' '
                      << (avecOutside ? "DEHORS" : "DEDANS") << '\n';
        }
    }
    std::cout << "DEHORS SANS " << outsideSans << " AVEC " << outsideAvec
              << '\n';
    return 0;
}
