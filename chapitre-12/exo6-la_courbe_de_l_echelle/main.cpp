#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string mode;
    long long w, h;
    cin >> mode >> w >> h;
    if (mode == "SIM") w /= 2;

    long long a, b, budget;
    cin >> a >> b >> budget;
    int n;
    cin >> n;
    cout << "RECOMMANDE " << w << ' ' << h << '\n';

    long long best = 0;
    bool found = false;
    for (int i = 0; i < n; ++i) {
        long long scale;
        cin >> scale;
        if (scale < 20) scale = 20;
        if (scale > 200) scale = 200;
        long long width = w * scale / 100;
        long long height = h * scale / 100;
        if (width < 64) width = 64;
        if (height < 64) height = 64;
        long long pixels = width * height;
        long long gpu = a + b * pixels / 1000000;
        bool ok = gpu <= budget;
        cout << scale << ' ' << width << ' ' << height << ' ' << pixels << ' ' << gpu
             << (ok ? " OK\n" : " TROP\n");
        if (ok && (!found || scale > best)) { found = true; best = scale; }
    }
    if (!found) cout << "MEILLEURE AUCUNE\n";
    else cout << "MEILLEURE " << best << '\n';
}
