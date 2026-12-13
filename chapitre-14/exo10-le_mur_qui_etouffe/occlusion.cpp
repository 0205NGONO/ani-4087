#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

namespace {
using Segment = struct {
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

long long cross(long long ax, long long az, long long bx, long long bz) {
    return ax * bz - az * bx;
}

bool pointOnSegment(long long px, long long pz,
                    const Segment& wall) {
    const long long dx = wall.x2 - wall.x1;
    const long long dz = wall.z2 - wall.z1;
    const long long wx = px - wall.x1;
    const long long wz = pz - wall.z1;
    if (cross(dx, dz, wx, wz) != 0) return false;
    return px >= std::min(wall.x1, wall.x2) &&
           px <= std::max(wall.x1, wall.x2) &&
           pz >= std::min(wall.z1, wall.z2) &&
           pz <= std::max(wall.z1, wall.z2);
}

bool segmentsIntersect(long long ax, long long az,
                       long long bx, long long bz,
                       const Segment& wall) {
    const long long rX = bx - ax;
    const long long rZ = bz - az;
    const long long sX = wall.x2 - wall.x1;
    const long long sZ = wall.z2 - wall.z1;
    const long long c1 = cross(rX, rZ, wall.x1 - ax, wall.z1 - az);
    const long long c2 = cross(rX, rZ, wall.x2 - ax, wall.z2 - az);
    if (c1 == 0 || c2 == 0) {
        if (pointOnSegment(wall.x1, wall.z1,
                           Segment{ax, az, bx, bz})) return true;
        if (pointOnSegment(wall.x2, wall.z2,
                           Segment{ax, az, bx, bz})) return true;
    }
    if ((c1 < 0 && c2 < 0) || (c1 > 0 && c2 > 0)) return false;
    const long long d1 = cross(sX, sZ, ax - wall.x1, az - wall.z1);
    const long long d2 = cross(sX, sZ, bx - wall.x1, bz - wall.z1);
    if (d1 == 0 || d2 == 0) {
        if (pointOnSegment(ax, az, wall)) return true;
        if (pointOnSegment(bx, bz, wall)) return true;
    }
    return !((d1 < 0 && d2 < 0) || (d1 > 0 && d2 > 0));
}
}

int main() {
    long long e, sourceX, sourceZ;
    int wallCount;
    if (!(std::cin >> e >> sourceX >> sourceZ >> wallCount)) {
        return 0;
    }
    std::vector<Segment> walls(wallCount);
    for (Segment& wall : walls) {
        std::cin >> wall.x1 >> wall.z1 >> wall.x2 >> wall.z2;
    }
    int positionCount;
    std::cin >> positionCount;

    int previousOne = -1;
    int previousThree = -1;
    int maximumJumpOne = 0;
    int maximumJumpThree = 0;

    for (int position = 1; position <= positionCount; ++position) {
        long long lx, lz;
        std::cin >> lx >> lz;
        const long long targetsX[3] = {sourceX, sourceX + e, sourceX};
        const long long targetsZ[3] = {sourceZ, sourceZ, sourceZ + e};
        int blockedThree = 0;
        for (int ray = 0; ray < 3; ++ray) {
            bool blocked = false;
            for (const Segment& wall : walls) {
                if (segmentsIntersect(lx, lz, targetsX[ray], targetsZ[ray],
                                      wall)) {
                    blocked = true;
                    break;
                }
            }
            if (blocked) ++blockedThree;
        }
        int blockedFirst = 0;
        for (const Segment& wall : walls) {
            if (segmentsIntersect(lx, lz, sourceX, sourceZ, wall)) {
                blockedFirst = 1;
                break;
            }
        }
        const int v1 = 1000 - 700 * blockedFirst;
        const int c1 = 1000 - 900 * blockedFirst;
        const int v3 = static_cast<int>(
            std::llround(1000.0 - 700.0 * blockedThree / 3.0));
        const int c3 = 1000 - 300 * blockedThree;

        if (previousOne >= 0) {
            maximumJumpOne = std::max(maximumJumpOne,
                                      std::abs(v1 - previousOne));
        }
        if (previousThree >= 0) {
            maximumJumpThree = std::max(maximumJumpThree,
                                        std::abs(v3 - previousThree));
        }
        previousOne = v1;
        previousThree = v3;

        std::cout << position << " UN " << blockedFirst << ' ' << v1 << ' '
                  << c1 << " TROIS " << blockedThree << ' ' << v3 << ' '
                  << c3 << '\n';
    }
    std::cout << "SAUT_MAX UN " << maximumJumpOne
              << " TROIS " << maximumJumpThree << '\n';
}
