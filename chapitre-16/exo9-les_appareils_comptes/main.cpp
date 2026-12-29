#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::string retirerCouleurs(const std::string& ligne) {
    std::string resultat;
    size_t i = 0;
    while (i < ligne.size()) {
        if (ligne[i] == '\x1b' && i + 1 < ligne.size() && ligne[i + 1] == '[') {
            i += 2;
            while (i < ligne.size() &&
                   ((ligne[i] >= '0' && ligne[i] <= '9') || ligne[i] == ';')) {
                ++i;
            }
            if (i < ligne.size()) {
                ++i;
            }
        } else {
            resultat.push_back(ligne[i]);
            ++i;
        }
    }
    return resultat;
}

static std::vector<std::string> decouper(const std::string& ligne) {
    std::istringstream flux(ligne);
    std::vector<std::string> champs;
    std::string champ;
    while (flux >> champ) {
        champs.push_back(champ);
    }
    return champs;
}

static bool estSerieValide(const std::string& texte) {
    if (texte.empty()) {
        return false;
    }
    size_t fin = texte.size();
    size_t deuxPoints = texte.find(':');
    if (deuxPoints != std::string::npos) {
        if (deuxPoints + 1 >= texte.size()) {
            return false;
        }
        for (size_t i = deuxPoints + 1; i < texte.size(); ++i) {
            if (!std::isdigit(static_cast<unsigned char>(texte[i]))) {
                return false;
            }
        }
        fin = deuxPoints;
    }
    bool contientAlnum = false;
    for (size_t i = 0; i < fin; ++i) {
        unsigned char c = static_cast<unsigned char>(texte[i]);
        if (std::isalnum(c)) {
            contientAlnum = true;
        } else if (c != '.' && c != '_' && c != '-') {
            return false;
        }
    }
    return contientAlnum;
}

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string ligne;
    bool enteteVu = false;
    std::vector<Appareil> appareils;

    while (std::getline(std::cin, ligne)) {
        std::string propre = retirerCouleurs(ligne);
        std::vector<std::string> champs = decouper(propre);
        if (champs.empty()) {
            continue;
        }
        if (!enteteVu) {
            if (champs[0] == "SERIAL") {
                enteteVu = true;
            }
            continue;
        }
        if (champs.size() >= 4 && estSerieValide(champs[0])) {
            Appareil a;
            a.serie = champs[0];
            a.etat = champs[1];
            a.abi = champs.back();
            appareils.push_back(a);
        }
    }

    for (size_t i = 0; i < appareils.size(); ++i) {
        std::cout << i + 1 << ' ' << appareils[i].serie << ' '
                  << appareils[i].etat << '\n';
    }

    int prets = 0;
    bool unauthorized = false;
    bool offline = false;
    const Appareil* premierPret = nullptr;
    bool abiMelangees = false;
    for (const Appareil& a : appareils) {
        if (a.etat == "device") {
            ++prets;
            if (premierPret == nullptr) {
                premierPret = &a;
            } else if (a.abi != premierPret->abi) {
                abiMelangees = true;
            }
        } else if (a.etat == "unauthorized") {
            unauthorized = true;
        } else if (a.etat == "offline") {
            offline = true;
        }
    }

    std::cout << "APPAREILS " << appareils.size() << " PRETS " << prets
              << '\n';

    if (prets == 0) {
        if (unauthorized) {
            std::cout << "NON_AUTORISE\n";
        } else if (offline) {
            std::cout << "HORS_LIGNE\n";
        } else {
            std::cout << "AUCUN\n";
        }
    } else if (abiMelangees) {
        std::cout << "ABI_MELANGEES\n";
    } else {
        std::cout << "CIBLE " << premierPret->serie << ' ' << premierPret->abi
                  << '\n';
    }
    return 0;
}
