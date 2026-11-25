#include <cstdint>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int hz;
    cin >> hz;
    cin.ignore();
    string poseLine;
    getline(cin, poseLine);
    int t = 0;
    cin >> t;
    cin.ignore();

    int period = (hz <= 1) ? (1000000000 / 72) : (1000000000 / hz);
    cout << "PERIODE " << period << '\n';
    int yaw = 0, pitch = 0, x = 0, y = 1700, z = 0;
    if (poseLine.rfind("FIXE ", 0) == 0) {
        size_t p = 5;
        sscanf(poseLine.c_str() + p, "%d %d %d %d %d", &yaw, &pitch, &x, &y, &z);
    }
    cout << "POSE " << yaw << ' ' << pitch << ' ' << x << ' ' << y << ' ' << z << '\n';

    if (t == 0) {
        cout << "BRUT IDENTIQUE\nRELATIF IDENTIQUE\n";
        return 0;
    }

    vector<int64_t> a(t), b(t);
    for (int i = 0; i < t; ++i) cin >> a[i];
    for (int i = 0; i < t; ++i) cin >> b[i];

    int64_t brutFirst = -1, relativeFirst = -1;
    for (int i = 0; i < t; ++i) {
        int64_t predictedA = a[i] + period;
        int64_t predictedB = b[i] + period;
        int64_t brut = predictedB - predictedA;
        int64_t relative = (predictedB - (b[0] + period)) -
                           (predictedA - (a[0] + period));
        int64_t scripted = static_cast<int64_t>(i + 1) * period;
        cout << (i + 1) << " BRUT " << brut
             << " RELATIF " << relative
             << " SCRIPTE " << scripted << '\n';
        if (brutFirst == -1 && brut != 0) brutFirst = i + 1;
        if (relativeFirst == -1 && relative != 0) relativeFirst = i + 1;
    }
    if (brutFirst == -1) cout << "BRUT IDENTIQUE\n";
    else cout << "BRUT DIFFERENT " << brutFirst << '\n';
    if (relativeFirst == -1) cout << "RELATIF IDENTIQUE\n";
    else cout << "RELATIF DIFFERENT " << relativeFirst << '\n';
}
