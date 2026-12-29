#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Mur {
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

static long long aimanter(long long valeur, long long pas) {
    long long quotient = valeur / pas;
    long long reste = valeur % pas;
    long long absReste = reste < 0 ? -reste : reste;
    if (absReste * 2 >= pas) {
        if (valeur >= 0) {
            ++quotient;
        } else {
            --quotient;
        }
    }
    return quotient * pas;
}

static long long racineEntiere(long long valeur) {
    long long r = static_cast<long long>(std::sqrt(static_cast<long double>(valeur)));
    while ((r + 1) * (r + 1) <= valeur) {
        ++r;
    }
    while (r * r > valeur) {
        --r;
    }
    return r;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long pas = 0;
    int n = 0;
    if (!(std::cin >> pas >> n)) {
        return 0;
    }

    std::vector<Mur> murs;
    for (int i = 0; i < n; ++i) {
        std::string mode;
        long long x1 = 0;
        long long z1 = 0;
        long long x2 = 0;
        long long z2 = 0;
        std::cin >> mode >> x1 >> z1 >> x2 >> z2;
        if (mode == "AIMANTE") {
            x1 = aimanter(x1, pas);
            z1 = aimanter(z1, pas);
            x2 = aimanter(x2, pas);
            z2 = aimanter(z2, pas);
        }
        Mur mur;
        mur.x1 = x1;
        mur.z1 = z1;
        mur.x2 = x2;
        mur.z2 = z2;
        murs.push_back(mur);
        std::cout << i + 1 << ' ' << x1 << ' ' << z1 << ' ' << x2 << ' ' << z2
                  << '\n';
    }

    if (n == 0) {
        std::cout << "JOINTS 0 SUR 0\n";
        std::cout << "FENTE_MAX 0\n";
        return 0;
    }

    int joints = 0;
    long long fenteMax = 0;
    for (int i = 0; i < n; ++i) {
        const Mur& courant = murs[static_cast<size_t>(i)];
        const Mur& suivant = murs[static_cast<size_t>((i + 1) % n)];
        long long ex = courant.x2 - suivant.x1;
        long long ez = courant.z2 - suivant.z1;
        if (ex == 0 && ez == 0) {
            ++joints;
        }
        long long fente = racineEntiere(ex * ex + ez * ez);
        if (fente > fenteMax) {
            fenteMax = fente;
        }
    }

    std::cout << "JOINTS " << joints << " SUR " << n << '\n';
    std::cout << "FENTE_MAX " << fenteMax << '\n';
    return 0;
}
