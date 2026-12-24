#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct TypeInfo {
    int size;
    int alignment;
};

TypeInfo infoFor(const std::string& name) {
    if (name == "U8" || name == "BOOL") return {1, 1};
    if (name == "U16") return {2, 2};
    if (name == "U32" || name == "F32") return {4, 4};
    if (name == "F64") return {8, 8};
    if (name == "VEC3") return {12, 4};
    if (name == "QUAT") return {16, 4};
    if (name == "POSE") return {28, 4};
    return {1, 1};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int fieldCount = 0;
    if (!(std::cin >> fieldCount)) {
        return 0;
    }
    std::vector<std::string> names(static_cast<size_t>(fieldCount));
    for (std::string& name : names) {
        std::cin >> name;
    }

    long long offset = 0;
    long long raw = 0;
    int maxAlignment = 1;
    for (int i = 0; i < fieldCount; ++i) {
        const TypeInfo info = infoFor(names[static_cast<size_t>(i)]);
        offset = ((offset + info.alignment - 1) / info.alignment) *
                 info.alignment;
        std::cout << (i + 1) << ' ' << names[static_cast<size_t>(i)] << ' '
                  << offset << '\n';
        offset += info.size;
        raw += info.size;
        maxAlignment = std::max(maxAlignment, info.alignment);
    }

    long long structure = 0;
    if (fieldCount > 0) {
        structure = ((offset + maxAlignment - 1) / maxAlignment) * maxAlignment;
    }
    const long long datagram = structure + 28;

    std::cout << "BRUT " << raw << '\n';
    std::cout << "STRUCTURE " << structure << '\n';
    std::cout << "DATAGRAMME " << datagram << '\n';

    int lineCount = 0;
    if (!(std::cin >> lineCount)) {
        return 0;
    }
    for (int i = 0; i < lineCount; ++i) {
        long long people = 0;
        long long rate = 0;
        std::cin >> people >> rate;
        const long long octets = structure * people * rate;
        const long long tenths = (octets * 10 + 512) / 1024;
        std::cout << people << ' ' << rate << ' ' << octets << ' '
                  << (tenths / 10) << '.' << (tenths % 10) << '\n';
    }
    return 0;
}
