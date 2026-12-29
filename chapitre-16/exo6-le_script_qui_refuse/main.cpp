#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::string normaliserChemin(std::string chemin) {
    for (char& c : chemin) {
        if (c == '\\') {
            c = '/';
        } else if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    while (!chemin.empty() && chemin.back() == '/') {
        chemin.pop_back();
    }
    return chemin;
}

static bool commenceParDossier(const std::string& chemin,
                               const std::string& depot) {
    return chemin.size() > depot.size() + 1 &&
           chemin.compare(0, depot.size(), depot) == 0 &&
           chemin[depot.size()] == '/';
}

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int scenarios = 0;
    if (!(std::cin >> scenarios)) {
        return 0;
    }
    std::string reste;
    std::getline(std::cin, reste);

    if (scenarios == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int s = 1; s <= scenarios; ++s) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            ligne.clear();
        }
        std::istringstream flux(ligne);
        std::string configuration;
        std::string depot;
        std::string cle;
        std::string journal;
        int nombreAppareils = 0;
        flux >> configuration >> depot >> cle >> journal >> nombreAppareils;

        std::vector<Appareil> appareils;
        for (int i = 0; i < nombreAppareils; ++i) {
            Appareil a;
            flux >> a.serie >> a.etat >> a.abi;
            appareils.push_back(a);
        }
        std::string mode;
        int codes[4] = {0, 0, 0, 0};
        flux >> mode;
        if (mode == "POUR_DE_VRAI") {
            for (int i = 0; i < 4; ++i) {
                flux >> codes[i];
            }
        }

        bool arrete = false;

        if (configuration != "Release") {
            std::cout << s << " ARRET CONFIGURATION\n";
            continue;
        }
        std::cout << s << " OK CONFIGURATION\n";

        if (cle == "AUCUNE") {
            std::cout << s << " ARRET CLE_ABSENTE\n";
            continue;
        }
        std::string cleNorm = normaliserChemin(cle);
        std::string depotNorm = normaliserChemin(depot);
        if (commenceParDossier(cleNorm, depotNorm)) {
            std::cout << s << " ARRET CLE_DANS_LE_DEPOT\n";
            continue;
        }
        std::cout << s << " OK CLE\n";

        if (journal == "OUI") {
            std::cout << s << " OK JOURNAL\n";
        } else {
            std::cout << s << " REMARQUE JOURNAL\n";
        }

        int prets = 0;
        bool unauthorized = false;
        bool offline = false;
        const Appareil* premierPret = nullptr;
        bool abiMelangees = false;
        for (const Appareil& a : appareils) {
            if (a.etat == "unauthorized") {
                unauthorized = true;
            } else if (a.etat == "offline") {
                offline = true;
            } else if (a.etat == "device") {
                ++prets;
                if (premierPret == nullptr) {
                    premierPret = &a;
                } else if (a.abi != premierPret->abi) {
                    abiMelangees = true;
                }
            }
        }

        if (prets == 0) {
            if (unauthorized) {
                std::cout << s << " ARRET NON_AUTORISE\n";
            } else if (offline) {
                std::cout << s << " ARRET HORS_LIGNE\n";
            } else {
                std::cout << s << " ARRET AUCUN_APPAREIL\n";
            }
            continue;
        }
        std::cout << s << " OK APPAREILS " << prets << '\n';

        if (abiMelangees) {
            std::cout << s << " ARRET ABI_MELANGEES\n";
            continue;
        }
        std::cout << s << " OK ABI " << premierPret->abi << '\n';

        std::cout << s << " TOUT_PASSE\n";
        if (mode != "POUR_DE_VRAI") {
            std::cout << s << " RIEN_FAIT\n";
            continue;
        }

        const char* etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER",
                                 "INSTALLER"};
        bool echec = false;
        for (int i = 0; i < 4; ++i) {
            if (codes[i] == 0) {
                std::cout << s << " FAIT " << etapes[i] << '\n';
            } else {
                std::cout << s << " ECHEC " << etapes[i] << '\n';
                echec = true;
                break;
            }
        }
        if (!echec) {
            std::cout << s << " LIVRE\n";
        }
        (void)arrete;
    }
    return 0;
}
