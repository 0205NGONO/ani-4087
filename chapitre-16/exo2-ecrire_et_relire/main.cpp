#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int perduSix = 0;
    int diffSix = 0;
    int perduNeuf = 0;
    int diffNeuf = 0;

    for (int i = 1; i <= n; ++i) {
        std::string texte;
        std::cin >> texte;
        float v = std::strtof(texte.c_str(), nullptr);

        std::string t[2];
        std::string verdictValeur[2];
        std::string verdictTexte[2];
        const int chiffres[2] = {6, 9};

        for (int j = 0; j < 2; ++j) {
            char premier[64];
            std::snprintf(premier, sizeof(premier), "%.*g", chiffres[j], v);
            float r = std::strtof(premier, nullptr);
            char second[64];
            std::snprintf(second, sizeof(second), "%.*g", chiffres[j], r);

            t[j] = premier;
            verdictValeur[j] = (r == v) ? "GARDE" : "PERDU";
            verdictTexte[j] = (std::string(second) == t[j]) ? "MEME" : "DIFFERENT";

            if (verdictValeur[j] == "PERDU") {
                if (j == 0) {
                    ++perduSix;
                } else {
                    ++perduNeuf;
                }
            }
            if (verdictTexte[j] == "DIFFERENT") {
                if (j == 0) {
                    ++diffSix;
                } else {
                    ++diffNeuf;
                }
            }
        }

        std::cout << i << ' ' << t[0] << ' ' << verdictValeur[0] << ' '
                  << verdictTexte[0] << ' ' << t[1] << ' '
                  << verdictValeur[1] << ' ' << verdictTexte[1] << '\n';
    }

    std::cout << "SIX PERDUS " << perduSix << " DIFFERENTS " << diffSix << '\n';
    std::cout << "NEUF PERDUS " << perduNeuf << " DIFFERENTS " << diffNeuf << '\n';
    return 0;
}
