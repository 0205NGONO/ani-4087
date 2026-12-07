#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Configuration {
    std::string name;
    long long totalScore = 0;
    int firstCount = 0;
    int secondCount = 0;
};

int main() {
    int personCount;
    int configurationCount;
    if (!(std::cin >> personCount >> configurationCount)) {
        return 0;
    }
    if (personCount == 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::vector<Configuration> configurations(configurationCount);
    for (Configuration& configuration : configurations) {
        std::cin >> configuration.name;
    }

    std::vector<std::vector<int>> rankings;
    rankings.reserve(personCount);
    std::vector<long long> scoreByPassage(configurationCount, 0);

    for (int person = 0; person < personCount; ++person) {
        std::string personName;
        std::cin >> personName;
        std::vector<int> scores(configurationCount, 0);
        for (int i = 0; i < configurationCount; ++i) {
            std::string name;
            int score;
            std::cin >> name >> score;
            scoreByPassage[i] += score;
            for (int configuration = 0;
                 configuration < configurationCount; ++configuration) {
                if (configurations[configuration].name == name) {
                    scores[configuration] = score;
                    configurations[configuration].totalScore += score;
                    break;
                }
            }
        }

        std::vector<int> ranking(configurationCount);
        for (int i = 0; i < configurationCount; ++i) {
            ranking[i] = i;
        }
        std::stable_sort(ranking.begin(), ranking.end(),
            [&scores](int left, int right) {
                return scores[left] > scores[right];
            });

        std::cout << personName;
        for (int configuration : ranking) {
            std::cout << ' ' << configurations[configuration].name;
        }
        std::cout << '\n';

        if (!ranking.empty()) {
            ++configurations[ranking[0]].firstCount;
        }
        if (ranking.size() > 1) {
            ++configurations[ranking[1]].secondCount;
        }
        rankings.push_back(std::move(ranking));
    }

    bool identicalRankings = true;
    for (std::size_t i = 1; i < rankings.size(); ++i) {
        if (rankings[i] != rankings[0]) {
            identicalRankings = false;
            break;
        }
    }
    std::cout << "IDENTIQUES " << (identicalRankings ? "OUI" : "NON") << '\n';

    for (const Configuration& configuration : configurations) {
        std::cout << "MOYENNE " << configuration.name << ' '
                  << configuration.totalScore * 10 / personCount << '\n';
    }

    for (int rank = 0; rank < configurationCount; ++rank) {
        std::cout << "PASSAGE " << rank + 1 << ' '
                  << scoreByPassage[rank] * 10 / personCount << '\n';
    }

    std::cout << "PREMIER_PARTOUT ";
    bool firstFound = false;
    for (const Configuration& configuration : configurations) {
        if (configuration.firstCount == personCount) {
            std::cout << configuration.name << '\n';
            firstFound = true;
            break;
        }
    }
    if (!firstFound) std::cout << "AUCUNE\n";

    std::cout << "SECOND_PARTOUT ";
    bool secondFound = false;
    for (const Configuration& configuration : configurations) {
        if (configuration.secondCount == personCount) {
            std::cout << configuration.name << '\n';
            secondFound = true;
            break;
        }
    }
    if (!secondFound) std::cout << "AUCUNE\n";
}
