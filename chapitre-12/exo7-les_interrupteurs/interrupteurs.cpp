#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long all;
    int n;
    cin >> all >> n;
    vector<string> names(n);
    vector<long long> costs(n);
    for (int i = 0; i < n; ++i) {
        long long t;
        cin >> names[i] >> t;
        costs[i] = all - t;
    }
    vector<int> order(n);
    for (int i = 0; i < n; ++i) order[i] = i;
    stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return costs[a] > costs[b];
    });
    long long total = 0;
    for (int r = 0; r < n; ++r) {
        int i = order[r];
        cout << r + 1 << ' ' << names[i] << ' ' << costs[i] << '\n';
        total += costs[i];
    }
    cout << "TOTAL " << total << '\n';
    cout << "RESTE " << all - total << '\n';
}
