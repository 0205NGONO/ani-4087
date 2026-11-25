#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;
    if (k == 0) {
        cout << "AUCUNE MACHINE\n";
        return 0;
    }
    for (int i = 1; i <= k; ++i) {
        string d, v, l, r, b, g;
        cin >> d >> v >> l >> r >> b >> g;
        int charges = 0, releases = 0;
        bool headset = false;
        if (d == "SIMULATEUR") {
            cout << i << " BACKEND SIMULATEUR DEMANDE\n";
        } else {
            bool loaded = false;
            string source;
            bool variableAttempted = false;
            if (v != "-" && v != "ABSENT") {
                variableAttempted = true;
                cout << i << " VARIABLE CHARGEE\n";
                ++charges;
                loaded = true;
                source = "VARIABLE";
                if (v == "SANS") {
                    cout << i << " SANS_ENTREE\n";
                    ++releases;
                    loaded = false;
                }
            } else if (v == "-") {
            } else {
                cout << i << " VARIABLE IGNOREE\n";
            }
            if (!loaded && !variableAttempted && l != "ABSENT") {
                cout << i << " LOADER CHARGE\n";
                ++charges;
                loaded = true;
                source = "LOADER";
                if (l == "SANS") {
                    cout << i << " SANS_ENTREE\n";
                    ++releases;
                    loaded = false;
                }
            } else if (!loaded && !variableAttempted) {
                cout << i << " LOADER ABSENT\n";
            }
            if (!loaded) {
                cout << i << " DIRECT " << r << '\n';
                if (r == "BON" || r == "NEGO_KO") {
                    ++charges;
                    loaded = true;
                    source = "DIRECT";
                    if (r == "NEGO_KO") {
                        ++releases;
                        loaded = false;
                    }
                }
            }
            if (!loaded) {
                cout << i << " BACKEND INDISPONIBLE\n";
            } else {
                cout << i << " BACKEND OPENXR " << source << '\n';
                if (b == "NON") {
                    cout << i << " LIAISON ECHOUEE\n";
                    ++releases;
                    loaded = false;
                } else {
                    headset = true;
                }
            }
        }
        if (headset) {
            cout << i << " NIVEAU 1 CASQUE\n";
        } else if (g == "OUI") {
            cout << i << " NIVEAU 2 SIMULATEUR CARTE\n";
        } else {
            cout << i << " NIVEAU 3 SIMULATEUR LOGICIEL\n";
        }
        cout << i << " CHARGEES " << charges << " LIBEREES " << releases << '\n';
    }
}
