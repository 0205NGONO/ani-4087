#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    if (n == 0) {
        cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }
    vector<string> names(n);
    vector<long long> rates(n);
    long long first = 0;
    int best = 0;
    for (int i = 0; i < n; ++i) {
        long long w, h, y, f;
        cin >> names[i] >> w >> h >> y >> f;
        rates[i] = w * h * y * f;
        if (i == 0) first = rates[i];
        if (rates[i] > rates[best]) best = i;
    }
    for (int i = 0; i < n; ++i) cout << names[i] << " DEBIT " << rates[i] << '\n';
    for (int i = 0; i < n; ++i)
        cout << "RAPPORT " << names[i] << ' ' << rates[i] * 100 / first << '\n';
    cout << "PLUS_GOURMAND " << names[best] << '\n';
}
