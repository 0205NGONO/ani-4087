#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r;
    cin >> r;
    vector<string> order;
    set<string> seen;
    set<string> declare, ecrit, env, lit, getenv;
    for (int i = 0; i < r; ++i) {
        string name, action;
        cin >> name >> action;
        if (!seen.count(name)) {
            seen.insert(name);
            order.push_back(name);
        }
        if (action == "DECLARE") declare.insert(name);
        else if (action == "ECRIT") ecrit.insert(name);
        else if (action == "ENV") env.insert(name);
        else if (action == "LIT") lit.insert(name);
        else if (action == "GETENV") getenv.insert(name);
    }

    int menu = 0;
    for (const string& name : order) {
        string classe;
        if (getenv.count(name)) classe = "CACHE";
        else if (!lit.count(name)) classe = "FANTOME";
        else if (!ecrit.count(name) && !env.count(name)) classe = "CONSTANTE";
        else {
            classe = "MENU";
            ++menu;
        }
        cout << name << ' ' << classe << '\n';
    }
    cout << "MENU " << menu << " SUR " << order.size() << '\n';
}
