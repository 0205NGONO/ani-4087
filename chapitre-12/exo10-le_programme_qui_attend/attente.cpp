#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long budget;
    int r;
    cin >> budget >> r;
    if (r == 0) {
        cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (int s = 0; s < r; ++s) {
        string name;
        int n;
        cin >> name >> n;
        vector<long long> gpu(n), cpu(n), interval(n);
        for (int i = 0; i < n; ++i) cin >> gpu[i] >> cpu[i] >> interval[i];
        sort(gpu.begin(), gpu.end());
        sort(cpu.begin(), cpu.end());
        sort(interval.begin(), interval.end());
        int m = (n - 1) / 2;
        long long mg = gpu[m], mc = cpu[m], mi = interval[m];
        long long cadence = 1000000 / mi;
        cout << name << " GPU " << mg << " CPU " << mc << " INTERVALLE " << mi
             << " CADENCE " << cadence << ' ';

        bool gpuBig = 2 * mg > budget;
        bool cpuBig = 2 * mc > budget;
        if (gpuBig && cpuBig) cout << "LES_DEUX\n";
        else if (gpuBig) cout << "CARTE\n";
        else if (cpuBig) cout << "PROCESSEUR\n";
        else if (mi > budget) cout << "ATTENTE\n";
        else cout << "DANS_LE_BUDGET\n";
    }
}
