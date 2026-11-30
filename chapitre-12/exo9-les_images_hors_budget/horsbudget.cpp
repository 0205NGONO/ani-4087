#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long budget, width;
    int n;
    if (!(cin >> budget >> width >> n)) return 0;
    if (n == 0) {
        cout << "AUCUNE IMAGE\n";
        return 0;
    }

    vector<long long> times(n);
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        cin >> times[i];
        sum += times[i];
    }
    vector<long long> sorted = times;
    sort(sorted.begin(), sorted.end());
    long long median = sorted[(n - 1) / 2];
    long long maximum = sorted.back();

    int over = 0;
    for (long long t : times) if (t > budget) ++over;
    cout << "MOYENNE " << sum / n << '\n';
    cout << "MEDIANE " << median << '\n';
    cout << "MAX " << maximum << '\n';
    cout << "HORS_BUDGET " << over << '\n';
    cout << "POUR_MILLE " << static_cast<long long>(over) * 1000 / n << '\n';

    long long first = sorted.front() / width;
    if (sorted.front() < 0 && sorted.front() % width != 0) --first;
    first *= width;
    for (long long a = first; a <= maximum; a += width) {
        int count = 0;
        for (long long t : times) if (t >= a && t < a + width) ++count;
        cout << "HISTO " << a << ' ' << count << '\n';
    }

    int best = 0, bestStart = 0, current = 0, currentStart = 0;
    for (int i = 0; i < n; ++i) {
        if (times[i] > budget) {
            if (current == 0) currentStart = i;
            ++current;
            if (current > best) {
                best = current;
                bestStart = currentStart;
            }
        } else {
            current = 0;
        }
    }
    if (best == 0) cout << "SERIE 0\n";
    else cout << "SERIE " << best << " DEBUT " << bestStart + 1 << '\n';
}
