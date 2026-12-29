#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    const long long seuil = 102400;
    long long total = 0;
    long long gain = 0;
    bool listed = false;

    for (int i = 0; i < n; ++i) {
        std::string chemin;
        long long octets = 0;
        std::string type;
        std::cin >> chemin >> octets >> type;

        long long reduction = 1;
        std::string verdict;
        bool reduire = false;

        if (type == "TEXTURE") {
            long long livree = 0;
            long long employee = 0;
            std::cin >> livree >> employee;
            if (livree > employee) {
                long long rapport = livree / employee;
                reduction = rapport * rapport;
                verdict = "REDUIRE " + std::to_string(reduction);
                reduire = true;
            } else {
                verdict = "NECESSAIRE";
            }
        } else if (type == "EXECUTABLE") {
            std::string config;
            std::cin >> config;
            if (config == "Release") {
                verdict = "NECESSAIRE";
            } else {
                verdict = "REFAIRE_EN_RELEASE";
            }
        } else {
            verdict = "A_JUSTIFIER";
        }

        total += octets;
        if (octets > seuil) {
            listed = true;
            std::cout << chemin << ' ' << octets << ' ' << verdict << '\n';
            if (reduire) {
                gain += octets - octets / reduction;
            }
        }
    }

    if (!listed) {
        std::cout << "AUCUN\n";
    }
    std::cout << "TOTAL " << total << '\n';
    std::cout << "GAIN " << gain << '\n';
    std::cout << "APRES " << total - gain << '\n';
    return 0;
}
