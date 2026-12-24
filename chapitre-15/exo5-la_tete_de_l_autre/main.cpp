#include <cmath>
#include <iostream>
#include <string>

struct Vector3 {
    double x;
    double y;
    double z;
};

struct Quaternion {
    double x;
    double y;
    double z;
    double w;
};

Vector3 rotate(const Quaternion& q, const Vector3& v) {
    const Vector3 u{q.x, q.y, q.z};
    const Vector3 c1{u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z,
                     u.x * v.y - u.y * v.x};
    const Vector3 c2{u.y * c1.z - u.z * c1.y, u.z * c1.x - u.x * c1.z,
                     u.x * c1.y - u.y * c1.x};
    return Vector3{v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
                   v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
                   v.z + 2.0 * q.w * c1.z + 2.0 * c2.z};
}

long long toMilli(double value) {
    return std::llround(value * 1000.0);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string order;
    if (!(std::cin >> order)) {
        return 0;
    }
    int poseCount = 0;
    std::cin >> poseCount;

    constexpr double pi = 3.14159265358979323846;
    const Vector3 forward{0.0, 0.0, -1.0};
    const Vector3 up{0.0, 1.0, 0.0};

    int errors = 0;
    for (int i = 1; i <= poseCount; ++i) {
        long long yawDegrees = 0;
        long long pitchDegrees = 0;
        std::cin >> yawDegrees >> pitchDegrees;

        const double halfYaw =
            (static_cast<double>(yawDegrees) * pi / 180.0) / 2.0;
        const double halfPitch =
            (static_cast<double>(pitchDegrees) * pi / 180.0) / 2.0;
        const Quaternion sent{std::cos(halfYaw) * std::sin(halfPitch),
                              std::sin(halfYaw) * std::cos(halfPitch),
                              -std::sin(halfYaw) * std::sin(halfPitch),
                              std::cos(halfYaw) * std::cos(halfPitch)};
        const Quaternion received =
            order == "WXYZ" ? Quaternion{sent.y, sent.z, sent.w, sent.x} : sent;

        const Vector3 sentForward = rotate(sent, forward);
        const Vector3 sentUp = rotate(sent, up);
        const Vector3 receivedForward = rotate(received, forward);
        const Vector3 receivedUp = rotate(received, up);

        const long long eax = toMilli(sentForward.x);
        const long long eay = toMilli(sentForward.y);
        const long long eaz = toMilli(sentForward.z);
        const long long ehx = toMilli(sentUp.x);
        const long long ehy = toMilli(sentUp.y);
        const long long ehz = toMilli(sentUp.z);
        const long long rax = toMilli(receivedForward.x);
        const long long ray = toMilli(receivedForward.y);
        const long long raz = toMilli(receivedForward.z);
        const long long rhx = toMilli(receivedUp.x);
        const long long rhy = toMilli(receivedUp.y);
        const long long rhz = toMilli(receivedUp.z);

        const bool forwardEqual = eax == rax && eay == ray && eaz == raz;
        const bool upEqual = ehx == rhx && ehy == rhy && ehz == rhz;
        const char* verdict = forwardEqual && upEqual
                                  ? "JUSTE"
                                  : (forwardEqual ? "RENVERSE" : "FAUX");
        if (!(forwardEqual && upEqual)) {
            ++errors;
        }

        std::cout << i << " ENVOYE " << eax << ' ' << eay << ' ' << eaz << ' '
                  << ehx << ' ' << ehy << ' ' << ehz << '\n';
        std::cout << i << " RECU " << rax << ' ' << ray << ' ' << raz << ' '
                  << rhx << ' ' << rhy << ' ' << rhz << ' ' << verdict << '\n';
    }
    std::cout << "ERREURS " << errors << " SUR " << poseCount << '\n';
    return 0;
}
