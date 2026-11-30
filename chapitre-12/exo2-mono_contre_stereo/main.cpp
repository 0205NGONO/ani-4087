#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    long long mono = 0, stereo = 0;
    vector<string> doubles;
    for (int i = 0; i < n; ++i) {
        string name, point;
        long long cost;
        cin >> name >> cost >> point;
        mono += cost;
        if (point == "V") {
            stereo += 2 * cost;
            doubles.push_back(name);
        } else {
            stereo += cost;
        }
    }

    long long naive = 2 * mono;
    cout << "MONO " << mono << '\n';
    cout << "STEREO " << stereo << '\n';
    if (mono == 0) cout << "RAPPORT AUCUN\n";
    else cout << "RAPPORT " << stereo * 100 / mono << '\n';
    cout << "NAIF " << naive << '\n';
    cout << "ECONOMIE " << naive - stereo << '\n';
    cout << "DOUBLENT";
    if (doubles.empty()) cout << " AUCUN";
    else for (const string& name : doubles) cout << ' ' << name;
    cout << '\n';
}
