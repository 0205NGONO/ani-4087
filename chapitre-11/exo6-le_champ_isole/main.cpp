#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

bool wholeName(const string& text, const string& name) {
    size_t p = text.find(name);
    while (p != string::npos) {
        bool left = p == 0 || (!isalnum(static_cast<unsigned char>(text[p - 1])) && text[p - 1] != '_');
        size_t end = p + name.size();
        bool right = end == text.size() || (!isalnum(static_cast<unsigned char>(text[end])) && text[end] != '_');
        if (left && right) return true;
        p = text.find(name, p + 1);
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    getline(cin, line);
    istringstream c1(line);
    char tag;
    int kc;
    c1 >> tag >> kc;
    vector<string> c(kc);
    for (string& s : c) c1 >> s;

    getline(cin, line);
    istringstream d1(line);
    int md;
    d1 >> tag >> md;
    vector<string> d(md);
    for (string& s : d) d1 >> s;

    int n;
    cin >> n;
    cin.ignore();
    int decisions = 0, fuiteCount = 0, definiCount = 0;
    for (int i = 1; i <= n; ++i) {
        getline(cin, line);
        size_t space = line.find(' ');
        string zone = line.substr(0, space);
        string text = space == string::npos ? "" : line.substr(space + 1);
        size_t p = 0;
        while (p < text.size() && isspace(static_cast<unsigned char>(text[p]))) ++p;
        if (text.compare(p, 2, "//") == 0) continue;

        bool cName = false, dName = false;
        for (const string& name : c) if (wholeName(text, name)) cName = true;
        for (const string& name : d) if (wholeName(text, name)) dName = true;

        bool fuite = cName && (zone == "BOUCLE" || zone == "SCENE");
        bool defini = dName && zone != "FABRIQUE";
        if (zone == "INIT" && cName) ++decisions;
        if (fuite) {
            ++fuiteCount;
            cout << "FUITE " << i << ' ' << zone << '\n';
        }
        if (defini) {
            ++definiCount;
            cout << "DEFINI " << i << ' ' << zone << '\n';
        }
    }
    cout << "DECISIONS " << decisions << '\n';
    cout << "FUITES " << fuiteCount << '\n';
    cout << "DEFINIS " << definiCount << '\n';
    cout << ((fuiteCount == 0 && definiCount == 0) ? "ABSTRACTION TENUE\n" : "ABSTRACTION FUIT\n");
}
