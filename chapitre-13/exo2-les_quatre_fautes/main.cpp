#include <cmath>
#include <iostream>

int main() {
    constexpr double pi = 3.14159265358979323846;

    long long speed;
    int poseCount;
    if (!(std::cin >> speed >> poseCount)) {
        return 0;
    }
    if (poseCount == 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    int plongeCount = 0;
    int monteCount = 0;
    int lentCount = 0;
    int rouleCount = 0;
    int gardeCount = 0;

    for (int i = 1; i <= poseCount; ++i) {
        long long yawDegrees;
        long long pitchDegrees;
        long long rollDegrees;
        std::cin >> yawDegrees >> pitchDegrees >> rollDegrees;

        const double yaw = yawDegrees * pi / 180.0;
        const double pitch = pitchDegrees * pi / 180.0;
        const double roll = rollDegrees * pi / 180.0;
        const double forwardX = -std::cos(pitch) * std::sin(yaw);
        const double forwardY = std::sin(pitch);
        const double forwardZ = -std::cos(pitch) * std::cos(yaw);
        const double rightY = std::sin(roll) * std::cos(pitch);

        const long long vertical = std::llround(speed * forwardY);
        const long long horizontal = std::llround(
            speed * std::sqrt(forwardX * forwardX + forwardZ * forwardZ));
        const long long lateral = std::llround(speed * rightY);
        const bool guard = forwardX * forwardX + forwardZ * forwardZ <= 0.0001;
        const bool plonge = vertical < 0;
        const bool monte = vertical > 0;
        const bool lent = horizontal < speed;
        const bool roule = lateral != 0;

        plongeCount += plonge;
        monteCount += monte;
        lentCount += lent;
        rouleCount += roule;
        gardeCount += guard;

        std::cout << i << ' ' << vertical << ' ' << horizontal << ' '
                  << lateral;
        if (plonge) std::cout << " PLONGE";
        if (monte) std::cout << " MONTE";
        if (lent) std::cout << " LENT";
        if (roule) std::cout << " ROULE";
        if (guard) std::cout << " GARDE";
        if (!plonge && !monte && !lent && !roule && !guard) {
            std::cout << " AUCUNE";
        }
        std::cout << '\n';
    }

    std::cout << "PLONGE " << plongeCount << " MONTE " << monteCount
              << " LENT " << lentCount << " ROULE " << rouleCount
              << " GARDE " << gardeCount << '\n';
}
