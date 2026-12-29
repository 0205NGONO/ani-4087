#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Garde {
    int stableId;
    int reuseId;
    std::string nom;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::map<std::string, int> stableId;
    std::map<int, std::string> stableName;
    std::map<std::string, int> reuseId;
    std::map<int, std::string> reuseName;
    std::vector<Garde> gardes;

    int counter = 1;
    int errors = 0;

    for (int i = 0; i < n; ++i) {
        std::string op;
        std::cin >> op;

        if (op == "AJOUT") {
            std::string nom;
            std::cin >> nom;
            int sid = counter++;
            int rid = 1;
            while (reuseName.count(rid) != 0) {
                ++rid;
            }
            stableId[nom] = sid;
            stableName[sid] = nom;
            reuseId[nom] = rid;
            reuseName[rid] = nom;
        } else if (op == "SUPPR") {
            std::string nom;
            std::cin >> nom;
            int sid = stableId[nom];
            stableId.erase(nom);
            stableName.erase(sid);
            int rid = reuseId[nom];
            reuseId.erase(nom);
            reuseName.erase(rid);
        } else if (op == "GARDE") {
            std::string nom;
            std::cin >> nom;
            Garde g;
            g.stableId = stableId[nom];
            g.reuseId = reuseId[nom];
            g.nom = nom;
            gardes.push_back(g);
        } else if (op == "RETROUVE") {
            int g = 0;
            std::cin >> g;
            const Garde& garde = gardes[static_cast<size_t>(g - 1)];

            std::string stableFound = "ABSENT";
            auto itStable = stableName.find(garde.stableId);
            if (itStable != stableName.end()) {
                stableFound = itStable->second;
            }

            std::string reuseFound = "ABSENT";
            auto itReuse = reuseName.find(garde.reuseId);
            if (itReuse != reuseName.end()) {
                reuseFound = itReuse->second;
            }

            if (reuseFound != "ABSENT" && reuseFound != garde.nom) {
                ++errors;
            }

            std::cout << g << " STABLE " << stableFound << " REUTILISE "
                      << reuseFound << '\n';
        }
    }

    if (stableName.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const auto& entry : stableName) {
            std::cout << entry.first << ' ' << entry.second << '\n';
        }
    }
    std::cout << "PROCHAIN " << counter << '\n';
    std::cout << "ERREURS " << errors << '\n';
    return 0;
}
