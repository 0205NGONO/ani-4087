#include <iostream>

int main() {
    int count;
    if (!(std::cin >> count)) {
        return 0;
    }
    int incomplete = 0;
    for (int i = 1; i <= count; ++i) {
        long long fx, fy, fz, ux, uy, uz, sx, sy, sz;
        std::cin >> fx >> fy >> fz >> ux >> uy >> uz >> sx >> sy >> sz;
        const long long rx = fy * uz - fz * uy;
        const long long ry = fz * ux - fx * uz;
        const long long rz = fx * uy - fy * ux;
        const bool rightNull = rx == 0 && ry == 0 && rz == 0;
        const bool upNull = ux == 0 && uy == 0 && uz == 0;
        if (rightNull || upNull) ++incomplete;

        const char* side = "SANS_DROITE";
        if (!rightNull) {
            const long long r = sx * rx + sy * ry + sz * rz;
            side = r > 0 ? "DROITE" : r < 0 ? "GAUCHE" : "MILIEU";
        }
        const char* height;
        if (upNull) {
            height = "INCONNU";
        } else {
            const long long u = sx * ux + sy * uy + sz * uz;
            height = u > 0 ? "DESSUS" : u < 0 ? "DESSOUS" : "NIVEAU";
        }
        const long long f = sx * fx + sy * fy + sz * fz;
        const char* front = f > 0 ? "DEVANT" : f < 0 ? "DERRIERE" : "TRAVERS";
        std::cout << i << ' ' << side << ' ' << height << ' ' << front << '\n';
    }
    std::cout << "INCOMPLETS " << incomplete << " SUR " << count << '\n';
}
