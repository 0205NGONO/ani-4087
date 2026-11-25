#include <cctype>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();
    vector<string> lines(n);
    for (int i = 0; i < n; ++i) getline(cin, lines[i]);

    int header = 0;
    for (int i = 0; i < n; ++i) {
        size_t p = 0;
        while (p < lines[i].size() && (lines[i][p] == ' ' || lines[i][p] == '\t')) ++p;
        if (p == lines[i].size() || lines[i].compare(p, 2, "//") != 0) break;
        ++header;
    }

    vector<string> variables;
    for (int i = 0; i < header; ++i) {
        const string& s = lines[i];
        for (size_t p = 0; p < s.size(); ++p) {
            if (p + 3 <= s.size() && s[p] == 'N' && s[p + 1] == 'K' && s[p + 2] == '_') {
                if (p > 0) {
                    unsigned char c = static_cast<unsigned char>(s[p - 1]);
                    if (isalnum(c) || c == '_') continue;
                }
                size_t q = p;
                while (q < s.size()) {
                    unsigned char c = static_cast<unsigned char>(s[q]);
                    if (c == '_' || (c >= 'A' && c <= 'Z') || isdigit(c)) ++q;
                    else break;
                }
                if (q > p + 3 && q < s.size() && s[q] == '=') {
                    string name = s.substr(p, q - p);
                    bool found = false;
                    for (const string& v : variables) if (v == name) found = true;
                    if (!found) variables.push_back(name);
                }
            }
        }
    }

    if (n == 0) {
        cout << "ENTETE 0\nIGNOREES 0\nVARIABLE AUCUNE\nPART 0\n";
        return 0;
    }
    cout << "ENTETE " << header << '\n';
    cout << "IGNOREES " << (n - header) << '\n';
    if (variables.empty()) cout << "VARIABLE AUCUNE\n";
    else for (const string& v : variables) cout << "VARIABLE " << v << '\n';
    cout << "PART " << (100 * header / n) << '\n';
}
