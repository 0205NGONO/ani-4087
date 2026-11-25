#include <iostream>
#include <cstdint>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int hz, ipd, n;
    cin >> hz >> ipd >> n;
    int64_t x, y, z, k0, dk, vx;
    cin >> x >> y >> z >> k0 >> dk >> vx;

    int period = hz <= 1 ? 1000000000 / 72 : 1000000000 / hz;
    cout << "PERIODE " << period << '\n';
    for (int t = 1; t <= n; ++t) {
        int64_t k = (k0 + static_cast<int64_t>(t - 1) * dk) % 4;
        if (k < 0) k += 4;
        int64_t hx = x + static_cast<int64_t>(t - 1) * vx;
        int64_t rx, rz;
        if (k == 0) { rx = 1; rz = 0; }
        else if (k == 1) { rx = 0; rz = -1; }
        else if (k == 2) { rx = -1; rz = 0; }
        else { rx = 0; rz = 1; }
        int64_t gx = hx - (ipd / 2) * rx;
        int64_t gz = z - (ipd / 2) * rz;
        int64_t dx = hx + (ipd / 2) * rx;
        int64_t dz = z + (ipd / 2) * rz;
        cout << t << " G " << gx << ' ' << y << ' ' << gz
             << " D " << dx << ' ' << y << ' ' << dz
             << " I " << static_cast<long long>(t) * period << '\n';
    }
}
