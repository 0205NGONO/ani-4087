#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long myId = 0;
    std::string mode;
    if (!(std::cin >> myId >> mode)) {
        return 0;
    }
    long long eyeX = 0;
    long long eyeY = 0;
    long long eyeZ = 0;
    std::cin >> eyeX >> eyeY >> eyeZ;

    int colorCount = 0;
    std::cin >> colorCount;
    std::vector<std::string> colors(static_cast<size_t>(colorCount));
    for (std::string& color : colors) {
        std::cin >> color;
    }

    const long long forwardX[4] = {0, -1, 0, 1};
    const long long forwardZ[4] = {-1, 0, 1, 0};
    const long long rightX[4] = {1, 0, -1, 0};
    const long long rightZ[4] = {0, -1, 0, 1};

    std::map<long long, int> rankById;
    int nextRank = 0;
    int drawn = 0;
    bool screenUniform = false;

    int poseCount = 0;
    std::cin >> poseCount;
    for (int i = 0; i < poseCount; ++i) {
        long long id = 0;
        long long headX = 0;
        long long headY = 0;
        long long headZ = 0;
        long long yaw = 0;
        std::cin >> id >> headX >> headY >> headZ >> yaw;

        if (mode == "FILTRE" && id == myId) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        if (rankById.find(id) == rankById.end()) {
            rankById[id] = nextRank;
            ++nextRank;
        }
        const int rank = rankById[id];
        const std::string& color =
            colors[static_cast<size_t>(rank) % static_cast<size_t>(colorCount)];

        const long long turn = ((yaw % 4) + 4) % 4;
        const long long fx = forwardX[turn];
        const long long fz = forwardZ[turn];
        const long long rx = rightX[turn];
        const long long rz = rightZ[turn];

        std::cout << id << " COULEUR " << color << " REGARD "
                  << (headX + 100 * fx) << ' ' << headY << ' '
                  << (headZ + 100 * fz) << '\n';

        const long long vx = eyeX - headX;
        const long long vy = eyeY - headY;
        const long long vz = eyeZ - headZ;
        const long long g = vx * rx + vz * rz;
        const long long f = vx * fx + vz * fz;
        if (std::llabs(g) < 90 && std::llabs(vy) < 110 &&
            std::llabs(f) < 100) {
            screenUniform = true;
        }
        ++drawn;
    }

    std::cout << "DESSINES " << drawn << " CUBES " << (3 * drawn) << '\n';
    std::cout << "ECRAN " << (screenUniform ? "UNI" : "NORMAL") << '\n';
    return 0;
}
