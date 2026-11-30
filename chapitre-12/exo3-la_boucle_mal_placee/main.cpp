#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long v, dt;
    int t;
    if (!(cin >> v >> dt >> t)) return 0;
    int n;
    cin >> n;

    long long expected = static_cast<long long>(t) * v * dt;
    cout << "ATTENDUE " << expected << '\n';
    int falseLoops = 0;
    for (int i = 1; i <= n; ++i) {
        int eyes, k;
        string where;
        cin >> eyes >> where >> k;
        int updates = (where == "DEHORS") ? 1 : eyes;
        long long position = static_cast<long long>(t) * updates * v * dt / k;
        string verdict;
        if (updates == k) verdict = "JUSTE";
        else if (updates > k) verdict = "TROP_VITE";
        else verdict = "TROP_LENT";
        if (verdict != "JUSTE") ++falseLoops;
        cout << i << " MAJ " << updates << " POSITION " << position << ' ' << verdict << '\n';
    }
    cout << "FAUSSES " << falseLoops << '\n';
}
