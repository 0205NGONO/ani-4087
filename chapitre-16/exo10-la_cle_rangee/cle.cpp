#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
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

static std::string dossierDe(const std::string& chemin) {
    size_t position = chemin.rfind('/');
    if (position == std::string::npos) {
        return std::string();
    }
    return chemin.substr(0, position);
}

static bool dansDepot(const std::string& chemin, const std::string& depot) {
    return chemin.size() > depot.size() + 1 &&
           chemin.compare(0, depot.size(), depot) == 0 &&
           chemin[depot.size()] == '/';
}

struct Copie {
    std::string machine;
    std::string chemin;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string machineTravail;
    std::string depot;
    int nombreCopies = 0;
    if (!(std::cin >> machineTravail >> depot >> nombreCopies)) {
        return 0;
    }
    depot = normaliserChemin(depot);

    std::vector<Copie> copies;
    for (int i = 0; i < nombreCopies; ++i) {
        Copie c;
        std::cin >> c.machine >> c.chemin;
        c.chemin = normaliserChemin(c.chemin);
        copies.push_back(c);
    }

    std::string machineMotDePasse;
    std::string cheminMotDePasse;
    std::cin >> machineMotDePasse >> cheminMotDePasse;
    cheminMotDePasse = normaliserChemin(cheminMotDePasse);

    bool copieDansDepot = false;
    bool uneCopieAilleurs = false;
    bool motDePasseACote = false;
    std::set<std::pair<std::string, std::string>> endroits;

    std::pair<std::string, std::string> endroitMotDePasse(
        machineMotDePasse, dossierDe(cheminMotDePasse));

    for (size_t i = 0; i < copies.size(); ++i) {
        const Copie& c = copies[i];
        bool ici = (c.machine == machineTravail);
        std::string lieu = ici ? "ICI" : "AILLEURS";
        std::string depotVerdict = "HORS_DU_DEPOT";
        if (ici) {
            if (dansDepot(c.chemin, depot)) {
                depotVerdict = "DANS_LE_DEPOT";
                copieDansDepot = true;
            }
        } else {
            uneCopieAilleurs = true;
        }

        std::pair<std::string, std::string> endroit(c.machine,
                                                    dossierDe(c.chemin));
        endroits.insert(endroit);
        if (endroit == endroitMotDePasse) {
            motDePasseACote = true;
        }

        std::cout << i + 1 << ' ' << lieu << ' ' << depotVerdict << '\n';
    }

    size_t nombreEndroits = endroits.size();
    bool manqueEndroits = nombreEndroits < 3;
    bool aucuneCopieAilleurs = !uneCopieAilleurs;

    std::cout << "ENDROITS " << nombreEndroits << '\n';
    if (manqueEndroits) {
        std::cout << "MANQUE_ENDROITS\n";
    }
    if (aucuneCopieAilleurs) {
        std::cout << "AUCUNE_COPIE_AILLEURS\n";
    }
    if (motDePasseACote) {
        std::cout << "MOT_DE_PASSE_A_COTE\n";
    }

    bool valide = !manqueEndroits && !aucuneCopieAilleurs && !motDePasseACote &&
                  !copieDansDepot;
    std::cout << (valide ? "FICHE_VALIDE" : "FICHE_A_REPRENDRE") << '\n';
    return 0;
}
