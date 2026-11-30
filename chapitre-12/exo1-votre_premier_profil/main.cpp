#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n) || n == 0) {
        cout << "AUCUNE MESURE\n";
        return 0;
    }

    vector<long long> gpu(n), cpu(n), ordres(n), elimines(n), lots(n);
    for (int i = 0; i < n; ++i) {
        cin >> gpu[i] >> cpu[i] >> ordres[i] >> elimines[i] >> lots[i];
    }

    auto summary = [](vector<long long> values) {
        sort(values.begin(), values.end());
        int m = (static_cast<int>(values.size()) - 1) / 2;
        return pair<long long, long long>{values[m], values.back()};
    };

    auto gp = summary(gpu);
    auto cp = summary(cpu);
    auto op = summary(ordres);
    auto ep = summary(elimines);
    auto lp = summary(lots);

    cout << "GPU MEDIANE " << gp.first << " MAX " << gp.second << '\n';
    cout << "CPU MEDIANE " << cp.first << " MAX " << cp.second << '\n';
    cout << "ORDRES MEDIANE " << op.first << " MAX " << op.second << '\n';
    cout << "ELIMINES MEDIANE " << ep.first << " MAX " << ep.second << '\n';
    cout << "LOTS MEDIANE " << lp.first << " MAX " << lp.second << '\n';
    if (gp.first > cp.first) cout << "LIMITE CARTE\n";
    else if (cp.first > gp.first) cout << "LIMITE PROCESSEUR\n";
    else cout << "LIMITE EGALITE\n";
}
