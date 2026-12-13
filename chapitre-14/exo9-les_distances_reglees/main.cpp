#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    int configurationCount;
    if (!(std::cin >> configurationCount)) {
        return 0;
    }
    std::vector<std::string> models(configurationCount);
    std::vector<long long> minimums(configurationCount);
    std::vector<long long> maximums(configurationCount);
    std::vector<long long> percentages(configurationCount);
    for (int i = 0; i < configurationCount; ++i) {
        std::cin >> models[i] >> minimums[i] >> maximums[i] >> percentages[i];
    }
    int distanceCount;
    std::cin >> distanceCount;
    std::vector<long long> distances(distanceCount);
    for (long long& distance : distances) std::cin >> distance;

    std::cout << std::fixed << std::setprecision(3);
    for (int c = 0; c < configurationCount; ++c) {
        const double minimum = minimums[c];
        const double maximum = maximums[c];
        const double falloff = percentages[c] / 100.0;
        double smallest = 1.0;
        double largest = 0.0;
        for (long long distanceValue : distances) {
            const double distance = static_cast<double>(distanceValue);
            double gain = 1.0;
            if (models[c] == "INVERSE") {
                if (distance < minimum) gain = 1.0;
                else if (distance > maximum) gain = 0.0;
                else gain = minimum / (minimum + falloff * (distance - minimum));
            } else if (models[c] == "LINEAIRE") {
                gain = 1.0 - falloff * (distance - minimum)
                           / (maximum - minimum);
                gain = std::clamp(gain, 0.0, 1.0);
            } else if (models[c] == "EXPONENTIEL") {
                if (distance < minimum) gain = 1.0;
                else {
                    gain = std::pow(distance / minimum, -falloff);
                    gain = std::clamp(gain, 0.0, 1.0);
                }
            }
            const long long gainMilli = llround(gain * 1000.0);
            const double displayed = gainMilli / 1000.0;
            smallest = std::min(smallest, displayed);
            largest = std::max(largest, displayed);
            std::cout << c + 1 << ' ' << distanceValue << ' '
                      << displayed << '\n';
        }
        if (distances.empty()) {
            std::cout << c + 1 << " ECART 0.000\n";
        } else {
            const long long spread =
                llround((largest - smallest) * 1000.0);
            std::cout << c + 1 << " ECART " << spread / 1000.0 << '\n';
        }
    }
}
