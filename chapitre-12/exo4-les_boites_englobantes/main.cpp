#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long f;
    int v;
    if (!(cin >> f >> v)) return 0;
    if (v == 0) {
        cout << "AUCUNE VUE\n";
        return 0;
    }

    struct View { long long cx, cz; int k; };
    View views[1000];
    for (int i = 0; i < v; ++i) cin >> views[i].cx >> views[i].cz >> views[i].k;

    int n;
    cin >> n;
    struct Box { long long x, z, hx, hz; };
    Box boxes[1000];
    for (int i = 0; i < n; ++i) cin >> boxes[i].x >> boxes[i].z >> boxes[i].hx >> boxes[i].hz;

    for (int i = 0; i < v; ++i) {
        int justeElim = 0, justeDess = 0, oubliElim = 0, oubliDess = 0;
        for (int b = 0; b < n; ++b) {
            for (int forgotten = 0; forgotten < 2; ++forgotten) {
                long long bx = forgotten ? 0 : boxes[b].x;
                long long bz = forgotten ? 0 : boxes[b].z;
                long long hx = boxes[b].hx, hz = boxes[b].hz;
                long long cornersX[4] = {bx - hx, bx + hx, bx - hx, bx + hx};
                long long cornersZ[4] = {bz - hz, bz - hz, bz + hz, bz + hz};
                bool allRight = true, allLeft = true, allBack = true;
                for (int c = 0; c < 4; ++c) {
                    long long x = cornersX[c] - views[i].cx;
                    long long z = cornersZ[c] - views[i].cz;
                    long long rx = x, rz = z;
                    if (views[i].k == 1) { rx = z; rz = -x; }
                    else if (views[i].k == 2) { rx = -x; rz = -z; }
                    else if (views[i].k == 3) { rx = -z; rz = x; }
                    allRight = allRight && rx + rz > 0;
                    allLeft = allLeft && rz - rx > 0;
                    allBack = allBack && rz < -f;
                }
                bool elim = allRight || allLeft || allBack;
                if (forgotten) { if (elim) ++oubliElim; else ++oubliDess; }
                else { if (elim) ++justeElim; else ++justeDess; }
            }
        }
        cout << "VUE " << i + 1 << " JUSTE ELIMINES " << justeElim << " DESSINES " << justeDess << '\n';
        cout << "VUE " << i + 1 << " OUBLI ELIMINES " << oubliElim << " DESSINES " << oubliDess << '\n';
    }
}
