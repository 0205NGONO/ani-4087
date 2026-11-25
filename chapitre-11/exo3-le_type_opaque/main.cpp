#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int e;
    cin >> e;
    unordered_set<string> external;
    for (int i = 0; i < e; ++i) {
        string s;
        cin >> s;
        external.insert(s);
    }

    int f;
    cin >> f;
    unordered_map<string, vector<string>> graph;
    vector<string> names;
    for (int i = 0; i < f; ++i) {
        string name;
        int k;
        cin >> name >> k;
        names.push_back(name);
        vector<string> children(k);
        for (string& child : children) cin >> child;
        graph[name] = children;
    }

    int touched = 0, units = 0;
    for (const string& unit : names) {
        if (unit.size() < 4 || unit.substr(unit.size() - 4) != ".cpp") continue;
        ++units;
        unordered_set<string> visited{unit};
        unordered_map<string, string> parent;
        queue<string> pending;
        for (const string& child : graph[unit]) {
            if (!visited.count(child)) {
                visited.insert(child);
                parent[child] = unit;
                pending.push(child);
            }
        }
        string found;
        while (!pending.empty()) {
            string node = pending.front();
            pending.pop();
            if (external.count(node)) {
                found = node;
                break;
            }
            if (graph.count(node)) {
                for (const string& child : graph[node]) {
                    if (!visited.count(child)) {
                        visited.insert(child);
                        parent[child] = node;
                        pending.push(child);
                    }
                }
            }
        }

        if (found.empty()) {
            cout << unit << " NON\n";
        } else {
            vector<string> path;
            for (string node = found; node != unit; node = parent[node]) path.push_back(node);
            cout << unit << " OUI " << unit;
            for (auto it = path.rbegin(); it != path.rend(); ++it) cout << '>' << *it;
            cout << '\n';
            ++touched;
        }
    }
    cout << "TOUCHEES " << touched << " SUR " << units << '\n';
}
