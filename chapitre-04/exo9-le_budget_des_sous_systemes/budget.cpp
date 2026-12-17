#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

namespace {

uint32_t ValeurDrapeau(const std::string& name) {
    if (name == "RENDER2D") return 1u;
    if (name == "RENDER3D") return 2u;
    if (name == "TEXT") return 4u;
    if (name == "UI") return 8u;
    if (name == "SHADOW") return 16u;
    if (name == "POST_PROCESS") return 32u;
    if (name == "ALL") return UINT32_MAX;
    return 0u;
}

struct Configuration {
    std::string name;
    uint32_t flags = 0;
    std::vector<int64_t> times;
};

bool LireConfiguration(Configuration& config) {
    int count = 0;
    if (!(std::cin >> config.name >> count) || count < 0)
        return false;
    for (int i = 0; i < count; ++i) {
        std::string flag;
        if (!(std::cin >> flag))
            return false;
        const uint32_t value = ValeurDrapeau(flag);
        if (value == 0u)
            return false;
        config.flags |= value;
    }
    config.times.resize(10);
    for (int64_t& time : config.times)
        if (!(std::cin >> time))
            return false;
    return true;
}

int64_t Mediane(std::vector<int64_t> values) {
    std::sort(values.begin(), values.end());
    return (values[4] + values[5]) / 2;
}

int64_t Moyenne(const std::vector<int64_t>& values) {
    int64_t total = 0;
    for (int64_t value : values)
        total += value;
    return total / static_cast<int64_t>(values.size());
}

} // namespace

int main() {
    Configuration first, second;
    if (!LireConfiguration(first) || !LireConfiguration(second))
        return 1;

    const int64_t firstMedian = Mediane(first.times);
    const int64_t secondMedian = Mediane(second.times);
    const int64_t firstMean = Moyenne(first.times);
    const int64_t secondMean = Moyenne(second.times);

    std::cout << first.name << " VALEUR " << first.flags << '\n'
              << first.name << " MEDIANE " << firstMedian << '\n'
              << first.name << " MOYENNE " << firstMean << '\n'
              << second.name << " VALEUR " << second.flags << '\n'
              << second.name << " MEDIANE " << secondMedian << '\n'
              << second.name << " MOYENNE " << secondMean << '\n'
              << "ECART MEDIANES " << firstMedian - secondMedian << '\n'
              << "ECART MOYENNES " << firstMean - secondMean << '\n';
}
