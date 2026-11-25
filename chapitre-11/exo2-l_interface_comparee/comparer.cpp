#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int ka, kb;
    cin >> ka;
    vector<string> a(ka);
    for (string& s : a) cin >> s;
    cin >> kb;
    vector<string> b(kb);
    for (string& s : b) cin >> s;

    set<string> sa(a.begin(), a.end()), sb(b.begin(), b.end());
    set<string> unionSet = sa;
    unionSet.insert(sb.begin(), sb.end());
    set<string> common;
    for (const string& s : sa) if (sb.count(s)) common.insert(s);

    cout << "DEUX " << common.size() << '\n';
    for (const string& s : a) if (!sb.count(s)) cout << "SEUL_A " << s << '\n';
    for (const string& s : b) if (!sa.count(s)) cout << "SEUL_B " << s << '\n';
    cout << "DIFFERENTES " << (unionSet.size() - common.size())
         << " SUR " << unionSet.size() << '\n';
}
