#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static bool parseInt(const std::string& mot, long long& valeur) {
    if (mot.empty()) {
        return false;
    }
    char* fin = nullptr;
    long long v = std::strtoll(mot.c_str(), &fin, 10);
    if (fin == mot.c_str() || *fin != '\0') {
        return false;
    }
    valeur = v;
    return true;
}

static bool parseFloat(const std::string& mot, float& valeur) {
    if (mot.empty()) {
        return false;
    }
    char* fin = nullptr;
    float v = std::strtof(mot.c_str(), &fin);
    if (fin == mot.c_str() || *fin != '\0') {
        return false;
    }
    valeur = v;
    return true;
}

static std::vector<std::string> decouper(const std::string& ligne) {
    std::istringstream flux(ligne);
    std::vector<std::string> mots;
    std::string mot;
    while (flux >> mot) {
        mots.push_back(mot);
    }
    return mots;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        return 0;
    }

    std::vector<std::string> entete = decouper(ligne);
    long long version = 0;
    long long prochain = 0;
    bool enteteValide = entete.size() == 4 && entete[0] == "lieu" &&
                        parseInt(entete[2], version) &&
                        parseInt(entete[3], prochain) && prochain > 0;

    if (!enteteValide) {
        std::cout << "REFUS ENTETE\n";
        std::cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }
    if (version != 1) {
        std::cout << "REFUS VERSION\n";
        std::cout << "LIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    std::set<long long> idsCharges;
    long long charges = 0;
    long long ignores = 0;
    long long corriges = 0;
    long long prochainFinal = prochain;
    long long numeroLigne = 1;

    while (std::getline(std::cin, ligne)) {
        ++numeroLigne;
        std::vector<std::string> mots = decouper(ligne);

        if (mots.size() != 13 || mots[0] != "element") {
            std::cout << numeroLigne << " IGNOREE TRONQUEE\n";
            ++ignores;
            continue;
        }

        long long id = 0;
        bool lisible = parseInt(mots[1], id) && id > 0;
        float nombres[10];
        if (lisible) {
            for (int i = 0; i < 10; ++i) {
                if (!parseFloat(mots[3 + static_cast<size_t>(i)],
                                nombres[i])) {
                    lisible = false;
                    break;
                }
            }
        }
        if (!lisible) {
            std::cout << numeroLigne << " IGNOREE TRONQUEE\n";
            ++ignores;
            continue;
        }

        const std::string& forme = mots[2];
        if (forme != "cube" && forme != "plan" && forme != "sphere") {
            std::cout << numeroLigne << " IGNOREE FORME\n";
            ++ignores;
            continue;
        }

        if (idsCharges.count(id) != 0) {
            std::cout << numeroLigne << " IGNOREE DOUBLON\n";
            ++ignores;
            continue;
        }

        const float sx = nombres[7];
        const float sy = nombres[8];
        const float sz = nombres[9];
        if (sx <= 0.0f || sy <= 0.0f || sz <= 0.0f) {
            std::cout << numeroLigne << " IGNOREE TAILLE\n";
            ++ignores;
            continue;
        }

        float qx = nombres[3];
        float qy = nombres[4];
        float qz = nombres[5];
        float qw = nombres[6];
        float norme = std::sqrt(qx * qx + qy * qy + qz * qz + qw * qw);
        if (norme < 0.000001f) {
            std::cout << numeroLigne << " IGNOREE ORIENTATION\n";
            ++ignores;
            continue;
        }

        idsCharges.insert(id);
        ++charges;
        if (id + 1 > prochainFinal) {
            prochainFinal = id + 1;
        }

        if (std::fabs(norme - 1.0f) > 0.001f) {
            qx /= norme;
            qy /= norme;
            qz /= norme;
            qw /= norme;
            ++corriges;
            char ligneSortie[256];
            std::snprintf(ligneSortie, sizeof(ligneSortie),
                          "%lld CORRIGEE %.4f %.4f %.4f %.4f\n", numeroLigne,
                          static_cast<double>(qx), static_cast<double>(qy),
                          static_cast<double>(qz), static_cast<double>(qw));
            std::cout << ligneSortie;
        } else {
            std::cout << numeroLigne << " OK\n";
        }
    }

    std::cout << "CHARGES " << charges << " IGNORES " << ignores
              << " CORRIGES " << corriges << '\n';
    std::cout << "PROCHAIN " << prochainFinal << '\n';
    return 0;
}
