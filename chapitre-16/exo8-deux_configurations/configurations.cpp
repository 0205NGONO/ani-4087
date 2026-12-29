#include <cstdio>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long frequence = 0;
    if (!(std::cin >> frequence)) {
        return 0;
    }
    long long tailleDebug = 0;
    long long tailleRelease = 0;
    long long demarrageDebug = 0;
    long long demarrageRelease = 0;
    std::cin >> tailleDebug >> tailleRelease;
    std::cin >> demarrageDebug >> demarrageRelease;

    int n = 0;
    std::cin >> n;

    long long sommeDebug = 0;
    long long sommeRelease = 0;
    int faussesAlertes = 0;
    int vraisProblemes = 0;

    for (int i = 1; i <= n; ++i) {
        long long d = 0;
        long long r = 0;
        std::cin >> d >> r;
        sommeDebug += d;
        sommeRelease += r;

        bool edOk = d * frequence <= 10000;
        bool erOk = r * frequence <= 10000;
        std::string ed = edOk ? "OK" : "TROP";
        std::string er = erOk ? "OK" : "TROP";
        std::string verdict;
        if (edOk && erOk) {
            verdict = "RIEN";
        } else if (!edOk && erOk) {
            verdict = "FAUSSE_ALERTE";
            ++faussesAlertes;
        } else if (!edOk && !erOk) {
            verdict = "VRAI_PROBLEME";
        } else {
            verdict = "A_VERIFIER";
        }
        if (!erOk) {
            ++vraisProblemes;
        }
        std::cout << i << ' ' << ed << ' ' << er << ' ' << verdict << '\n';
    }

    char ligneSortie[128];
    std::snprintf(ligneSortie, sizeof(ligneSortie), "TAILLE %.2f\n",
                  static_cast<double>(tailleDebug) /
                      static_cast<double>(tailleRelease));
    std::cout << ligneSortie;
    std::snprintf(ligneSortie, sizeof(ligneSortie), "DEMARRAGE %.2f\n",
                  static_cast<double>(demarrageDebug) /
                      static_cast<double>(demarrageRelease));
    std::cout << ligneSortie;
    if (n > 0) {
        std::snprintf(ligneSortie, sizeof(ligneSortie), "IMAGE %.2f\n",
                      static_cast<double>(sommeDebug) /
                          static_cast<double>(sommeRelease));
        std::cout << ligneSortie;
    }
    std::cout << "FAUSSES_ALERTES " << faussesAlertes << " VRAIS_PROBLEMES "
              << vraisProblemes << '\n';
    return 0;
}
