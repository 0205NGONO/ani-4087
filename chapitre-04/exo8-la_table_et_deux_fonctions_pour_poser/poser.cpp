#include <iomanip>
#include <iostream>
#include <string>

struct Point {
    double x;
    double y;
    double z;
};

Point PoserAuSol(double x, double height, double z) {
    return {x, height / 2.0, z};
}

Point PoserSurTable(double x, double tableTop, double height, double z) {
    return {x, tableTop + height / 2.0, z};
}

void Afficher(const std::string& label, const Point& p) {
    std::cout << label << ' ' << p.x << ' ' << p.y << ' ' << p.z << '\n';
}

int main() {
    double length, depth, top, slab, foot, tx, tz;
    if (!(std::cin >> length >> depth >> top >> slab >> foot >> tx >> tz))
        return 1;

    std::cout << std::fixed << std::setprecision(1);
    Afficher("PLATEAU", {tx, top - slab / 2.0, tz});

    const double footHeight = top - slab;
    const double dx = length / 2.0 - foot;
    const double dz = depth / 2.0 - foot;
    const int signs[4][2] = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
    for (const auto& sign : signs) {
        const Point p = PoserAuSol(tx + sign[0] * dx, footHeight,
                                   tz + sign[1] * dz);
        Afficher("PIED", p);
    }

    int count;
    if (!(std::cin >> count) || count < 0)
        return 1;

    for (int i = 0; i < count; ++i) {
        std::string name, support;
        double sx, sy, sz, x, z;
        if (!(std::cin >> name >> sx >> sy >> sz >> x >> z >> support))
            return 1;
        if (support == "SOL")
            Afficher(name, PoserAuSol(x, sy, z));
        else if (support == "TABLE")
            Afficher(name, PoserSurTable(x, top, sy, z));
        else
            return 1;
    }
}
