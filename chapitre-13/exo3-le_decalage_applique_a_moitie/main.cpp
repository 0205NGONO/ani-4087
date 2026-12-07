#include <iostream>
#include <string>
#include <vector>

struct Object {
    std::string name;
    char type;
    long long x;
    long long y;
    long long z;
};

int main() {
    int stepCount;
    if (!(std::cin >> stepCount)) {
        return 0;
    }

    long long offsetX = 0;
    long long offsetZ = 0;
    for (int i = 0; i < stepCount; ++i) {
        long long dx;
        long long dz;
        std::cin >> dx >> dz;
        offsetX += dx;
        offsetZ += dz;
    }

    long long headX;
    long long headY;
    long long headZ;
    std::cin >> headX >> headY >> headZ;
    const long long cameraX = headX + offsetX;
    const long long cameraY = headY;
    const long long cameraZ = headZ + offsetZ;

    int objectCount;
    std::cin >> objectCount;
    std::vector<Object> objects(objectCount);
    for (Object& object : objects) {
        std::cin >> object.name >> object.type
                 >> object.x >> object.y >> object.z;
    }

    std::cout << "DECALAGE " << offsetX << ' ' << offsetZ << '\n';
    if (objectCount == 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    std::vector<std::string> detached;
    for (const Object& object : objects) {
        const long long correctX =
            (object.type == 'S' ? object.x + offsetX : object.x) - cameraX;
        const long long correctY = object.y - cameraY;
        const long long correctZ =
            (object.type == 'S' ? object.z + offsetZ : object.z) - cameraZ;
        const long long halfX = object.x - cameraX;
        const long long halfY = object.y - cameraY;
        const long long halfZ = object.z - cameraZ;

        std::cout << object.name << " JUSTE " << correctX << ' ' << correctY
                  << ' ' << correctZ << " MOITIE " << halfX << ' ' << halfY
                  << ' ' << halfZ << '\n';
        if (correctX != halfX || correctY != halfY || correctZ != halfZ) {
            detached.push_back(object.name);
        }
    }

    std::cout << "DECROCHES";
    if (detached.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const std::string& name : detached) {
            std::cout << ' ' << name;
        }
    }
    std::cout << '\n';
}
