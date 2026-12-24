#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int packetCount = 0;
    if (!(std::cin >> packetCount)) {
        return 0;
    }

    long long bondsSans = 0;
    long long bondsAvec = 0;
    long long reculSans = 0;
    long long reculAvec = 0;
    long long disorder = 0;
    long long rejected = 0;

    bool hasSans = false;
    long long previousFrameSans = 0;
    long long previousPositionSans = 0;

    bool hasAvec = false;
    long long lastFrameAvec = 0;
    long long previousPositionAvec = 0;

    bool hasMax = false;
    long long maxFrame = 0;

    for (int i = 1; i <= packetCount; ++i) {
        long long frame = 0;
        long long position = 0;
        std::cin >> frame >> position;

        if (hasMax && frame < maxFrame) {
            ++disorder;
        }
        if (!hasMax || frame > maxFrame) {
            maxFrame = frame;
            hasMax = true;
        }

        if (hasSans) {
            if (frame < previousFrameSans) {
                ++bondsSans;
            }
            const long long drop = previousPositionSans - position;
            if (drop > reculSans) {
                reculSans = drop;
            }
        }
        previousFrameSans = frame;
        previousPositionSans = position;
        hasSans = true;

        const bool apply = !hasAvec || frame >= lastFrameAvec;
        bool isRejected = false;
        if (apply) {
            if (hasAvec) {
                if (frame < lastFrameAvec) {
                    ++bondsAvec;
                }
                const long long drop = previousPositionAvec - position;
                if (drop > reculAvec) {
                    reculAvec = drop;
                }
            }
            lastFrameAvec = frame;
            previousPositionAvec = position;
            hasAvec = true;
        } else {
            ++rejected;
            isRejected = true;
        }

        std::cout << i << ' ' << frame << " SANS " << position << " AVEC ";
        if (isRejected) {
            std::cout << "JETE\n";
        } else {
            std::cout << position << '\n';
        }
    }

    std::cout << "BONDS SANS " << bondsSans << " AVEC " << bondsAvec << '\n';
    std::cout << "RECUL_MAX SANS " << reculSans << " AVEC " << reculAvec
              << '\n';
    std::cout << "DESORDRE " << disorder << " SUR " << packetCount << '\n';
    std::cout << "JETES " << rejected << '\n';
    return 0;
}
