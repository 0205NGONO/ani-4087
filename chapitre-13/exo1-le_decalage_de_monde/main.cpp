#include <cmath>
#include <iostream>

int main() {
    constexpr double pi = 3.14159265358979323846;

    long long speed;
    long long deadZone;
    int imageCount;
    if (!(std::cin >> speed >> deadZone >> imageCount)) {
        return 0;
    }

    if (imageCount == 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    double offsetX = 0.0;
    double offsetZ = 0.0;
    double distance = 0.0;

    for (int i = 1; i <= imageCount; ++i) {
        long long yawDegrees;
        long long pitchDegrees;
        long long stickX;
        long long stickY;
        long long elapsedMs;
        std::cin >> yawDegrees >> pitchDegrees >> stickX >> stickY >> elapsedMs;

        const long long stickSquared = stickX * stickX + stickY * stickY;
        const long long deadZoneSquared = deadZone * deadZone;
        const char* state = "MARCHE";
        double stepX = 0.0;
        double stepZ = 0.0;

        if (stickSquared < deadZoneSquared) {
            state = "ZONE_MORTE";
        } else {
            const double yaw = yawDegrees * pi / 180.0;
            const double pitch = pitchDegrees * pi / 180.0;
            double forwardX = -std::sin(yaw) * std::cos(pitch);
            double forwardZ = -std::cos(yaw) * std::cos(pitch);
            const double forwardLength = std::sqrt(
                forwardX * forwardX + forwardZ * forwardZ);

            if (forwardLength <= 0.0001) {
                state = "VERTICAL";
            } else {
                forwardX /= forwardLength;
                forwardZ /= forwardLength;
                const double rightX = -forwardZ;
                const double rightZ = forwardX;
                const double magnitude = std::sqrt(
                    static_cast<double>(stickSquared)) / 1000.0;
                const double deadZoneMagnitude = deadZone / 1000.0;
                const double usefulMagnitude =
                    (magnitude - deadZoneMagnitude) / (1.0 - deadZoneMagnitude);
                const double distanceThisFrame =
                    speed * usefulMagnitude * elapsedMs / 1000.0;
                const double directionX = stickX / (1000.0 * magnitude);
                const double directionY = stickY / (1000.0 * magnitude);

                stepX = (forwardX * directionY + rightX * directionX)
                    * distanceThisFrame;
                stepZ = (forwardZ * directionY + rightZ * directionX)
                    * distanceThisFrame;
                offsetX += stepX;
                offsetZ += stepZ;
                distance += std::sqrt(stepX * stepX + stepZ * stepZ);
            }
        }

        std::cout << i << ' ' << std::llround(offsetX) << ' '
                  << std::llround(offsetZ) << ' ' << state << '\n';
    }

    std::cout << "DISTANCE " << std::llround(distance) << '\n';
}
