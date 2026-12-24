#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

struct Pose {
    long long time;
    long long position;
    long long yaw;
};

double roundTenth(double value) {
    double rounded = std::round(value * 10.0) / 10.0;
    if (rounded == 0.0) {
        rounded = 0.0;
    }
    return rounded;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int poseCount = 0;
    if (!(std::cin >> poseCount)) {
        return 0;
    }
    std::vector<Pose> poses(static_cast<size_t>(poseCount));
    for (Pose& pose : poses) {
        std::cin >> pose.time >> pose.position >> pose.yaw;
    }

    int instantCount = 0;
    std::cin >> instantCount;
    std::vector<long long> instants(static_cast<size_t>(instantCount));
    for (long long& instant : instants) {
        std::cin >> instant;
    }

    std::cout << std::fixed << std::setprecision(1);

    bool hasPrevious = false;
    long long previousRaw = 0;
    double previousSmooth = 0.0;
    double maxJumpRaw = 0.0;
    double maxJumpSmooth = 0.0;

    for (long long u : instants) {
        size_t rawIndex = 0;
        for (size_t i = 0; i < poses.size(); ++i) {
            if (poses[i].time <= u) {
                rawIndex = i;
            } else {
                break;
            }
        }
        const long long rawPosition = poses[rawIndex].position;
        const long long rawYaw = poses[rawIndex].yaw;

        double smoothPosition = 0.0;
        double smoothYaw = 0.0;
        if (u <= poses.front().time) {
            smoothPosition = static_cast<double>(poses.front().position);
            smoothYaw = static_cast<double>(poses.front().yaw);
        } else if (u >= poses.back().time) {
            smoothPosition = static_cast<double>(poses.back().position);
            smoothYaw = static_cast<double>(poses.back().yaw);
        } else {
            size_t a = 0;
            for (size_t i = 0; i < poses.size(); ++i) {
                if (poses[i].time <= u) {
                    a = i;
                } else {
                    break;
                }
            }
            const Pose& first = poses[a];
            const Pose& second = poses[a + 1];
            const double duration =
                static_cast<double>(second.time - first.time);
            const double f = static_cast<double>(u - first.time) / duration;
            smoothPosition = static_cast<double>(first.position) +
                             f * static_cast<double>(second.position -
                                                      first.position);
            double diff = std::fmod(
                static_cast<double>(second.yaw - first.yaw) + 540.0, 360.0);
            if (diff < 0.0) {
                diff += 360.0;
            }
            const double shortest = diff - 180.0;
            smoothYaw = static_cast<double>(first.yaw) + f * shortest;
            while (smoothYaw < 0.0) {
                smoothYaw += 360.0;
            }
            while (smoothYaw >= 360.0) {
                smoothYaw -= 360.0;
            }
        }

        if (hasPrevious) {
            maxJumpRaw = std::max(
                maxJumpRaw,
                std::fabs(static_cast<double>(rawPosition - previousRaw)));
            maxJumpSmooth =
                std::max(maxJumpSmooth, std::fabs(smoothPosition - previousSmooth));
        }
        hasPrevious = true;
        previousRaw = rawPosition;
        previousSmooth = smoothPosition;

        std::cout << u << " BRUT " << rawPosition << ' ' << rawYaw
                  << " LISSE " << roundTenth(smoothPosition) << ' '
                  << roundTenth(smoothYaw) << '\n';
    }

    std::cout << "SAUT_MAX BRUT " << roundTenth(maxJumpRaw) << " LISSE "
              << roundTenth(maxJumpSmooth) << '\n';
    return 0;
}
