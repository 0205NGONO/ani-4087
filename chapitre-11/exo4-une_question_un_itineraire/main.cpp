#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;
    cin.ignore();
    for (int i = 1; i <= k; ++i) {
        string manifest;
        getline(cin, manifest);
        if (manifest == "-") {
            int l;
            cin >> l;
            cin.ignore();
            cout << i << " REGISTRE AUCUN\n";
            continue;
        }
        int l;
        cin >> l;
        cin.ignore();
        string text;
        string line;
        for (int j = 0; j < l; ++j) {
            getline(cin, line);
            text += line;
            text += '\n';
        }
        cout << i << " MANIFESTE " << manifest << '\n';
        if (l == -1) {
            cout << i << " ECHEC ILLISIBLE\n";
            continue;
        }
        size_t key = text.find("\"library_path\"");
        if (key == string::npos) {
            cout << i << " ECHEC CLE\n";
            continue;
        }
        size_t colon = text.find(':', key + 14);
        if (colon == string::npos) {
            cout << i << " ECHEC DEUX_POINTS\n";
            continue;
        }
        size_t first = text.find('"', colon);
        if (first == string::npos) {
            cout << i << " ECHEC GUILLEMET\n";
            continue;
        }
        size_t second = text.find('"', first + 1);
        if (second == string::npos) {
            cout << i << " ECHEC GUILLEMET\n";
            continue;
        }
        string value;
        for (size_t p = first + 1; p < second; ++p) {
            if (text[p] == '\\' && p + 1 < second && text[p + 1] == '\\') {
                value += '\\';
                ++p;
            } else {
                value += text[p];
            }
        }
        if (value.empty()) {
            cout << i << " ECHEC VIDE\n";
            continue;
        }
        cout << i << " VALEUR " << value << '\n';
        bool absolute = (value.size() >= 2 && value[1] == ':') ||
                        value[0] == '\\' || value[0] == '/';
        if (absolute) {
            cout << i << " ABSOLU\n";
            cout << i << " CHARGE " << value << '\n';
        } else {
            cout << i << " RELATIF\n";
            size_t slash = manifest.find_last_of("/\\");
            cout << i << " CHARGE " << manifest.substr(0, slash + 1) << value << '\n';
        }
    }
}
