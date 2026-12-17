#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

struct Vec3 {
    double x;
    double y;
    double z;
};

int Eclairement(int ambient, const Vec3& normal, const Vec3& direction,
                int intensity) {
    const double length = std::sqrt(direction.x * direction.x +
                                    direction.y * direction.y +
                                    direction.z * direction.z);
    if (length == 0.0)
        return ambient;
    const double cosine = -(normal.x * direction.x +
                            normal.y * direction.y +
                            normal.z * direction.z) / length;
    return static_cast<int>(std::lround(
        ambient + intensity * std::max(0.0, cosine)));
}

int main() {
    int ambient, count;
    if (!(std::cin >> ambient >> count) || count < 0)
        return 1;

    const Vec3 normals[] = {
        {0, 1, 0}, {0, 0, 1}, {0, 0, -1}, {1, 0, 0}, {-1, 0, 0}
    };
    const char* faces[] = {"SOL", "FOND", "ENTREE", "GAUCHE", "DROIT"};

    for (int i = 0; i < count; ++i) {
        std::string name;
        Vec3 direction{};
        int intensity;
        if (!(std::cin >> name >> direction.x >> direction.y >> direction.z
                      >> intensity))
            return 1;

        int minimum = 0;
        int maximum = 0;
        for (int face = 0; face < 5; ++face) {
            const int value = Eclairement(ambient, normals[face], direction,
                                          intensity);
            if (face == 0)
                minimum = maximum = value;
            else {
                minimum = std::min(minimum, value);
                maximum = std::max(maximum, value);
            }
            std::cout << name << ' ' << faces[face] << ' ' << value << '\n';
        }
        std::cout << name << " CONTRASTE " << maximum - minimum << '\n';
    }
}
