#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Mur {
    int id;
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    int boutonAvant = 0;
    long long coinX = 0;
    long long coinZ = 0;
    long long courantX = 0;
    long long courantZ = 0;
    int prochainId = 1;

    std::map<int, Mur> actifs;
    std::vector<Mur> faites;
    std::vector<Mur> defaites;

    for (int i = 1; i <= n; ++i) {
        std::string premier;
        std::cin >> premier;

        std::string phase;
        if (premier == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = faites.back();
                faites.pop_back();
                actifs.erase(mur.id);
                defaites.push_back(mur);
                phase = "ANNULE";
            }
        } else if (premier == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = defaites.back();
                defaites.pop_back();
                actifs[mur.id] = mur;
                faites.push_back(mur);
                phase = "REFAIT";
            }
        } else {
            int bouton = std::stoi(premier);
            long long x = 0;
            long long z = 0;
            std::cin >> x >> z;

            if (bouton == 1 && boutonAvant == 0) {
                coinX = x;
                coinZ = z;
                courantX = x;
                courantZ = z;
                phase = "DEBUT";
                boutonAvant = 1;
            } else if (bouton == 1 && boutonAvant == 1) {
                courantX = x;
                courantZ = z;
                phase = "APERCU";
            } else if (bouton == 0 && boutonAvant == 1) {
                long long dx = courantX - coinX;
                long long dz = courantZ - coinZ;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    Mur mur;
                    mur.id = prochainId++;
                    mur.x1 = coinX;
                    mur.z1 = coinZ;
                    mur.x2 = courantX;
                    mur.z2 = courantZ;
                    actifs[mur.id] = mur;
                    faites.push_back(mur);
                    defaites.clear();
                    phase = "POSE";
                }
                boutonAvant = 0;
            } else {
                phase = "VISEE";
                boutonAvant = 0;
            }
        }

        std::cout << i << ' ' << phase << ' ' << actifs.size() << ' '
                  << faites.size() << ' ' << defaites.size() << '\n';
    }

    if (actifs.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const auto& entry : actifs) {
            const Mur& mur = entry.second;
            std::cout << "MUR " << mur.id << ' ' << mur.x1 << ' ' << mur.z1
                      << ' ' << mur.x2 << ' ' << mur.z2 << '\n';
        }
    }
    return 0;
}
