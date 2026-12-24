#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long interval = 0;
    long long bound = 0;
    if (!(std::cin >> interval >> bound)) {
        return 0;
    }
    int count = 0;
    std::cin >> count;
    std::vector<long long> numbers(static_cast<size_t>(count));
    for (long long& value : numbers) {
        std::cin >> value;
    }

    if (count == 0) {
        std::cout << "RECUS 0\n"
                  << "DOUBLONS 0\n"
                  << "ATTENDUS 0\n"
                  << "PERDUS 0\n"
                  << "TAUX 0.00\n"
                  << "RAFALE 0\n"
                  << "SILENCE 0\n"
                  << "VERDICT FLUIDE\n";
        return 0;
    }

    std::sort(numbers.begin(), numbers.end());
    numbers.erase(std::unique(numbers.begin(), numbers.end()), numbers.end());

    const long long received = static_cast<long long>(numbers.size());
    const long long doubles = static_cast<long long>(count) - received;
    const long long expected = numbers.back() - numbers.front() + 1;
    const long long lost = expected - received;

    long long hundredths = 0;
    if (expected > 0) {
        const __int128 numerator = static_cast<__int128>(lost) * 10000;
        const __int128 denominator = static_cast<__int128>(expected);
        hundredths = static_cast<long long>((numerator * 2 + denominator) /
                                            (denominator * 2));
    }

    long long longestRun = 0;
    for (size_t i = 1; i < numbers.size(); ++i) {
        const long long gap = numbers[i] - numbers[i - 1] - 1;
        longestRun = std::max(longestRun, gap);
    }

    const long long silence = (longestRun + 1) * interval;
    const char* verdict = silence > bound ? "FIGE" : "FLUIDE";

    std::cout << "RECUS " << received << '\n';
    std::cout << "DOUBLONS " << doubles << '\n';
    std::cout << "ATTENDUS " << expected << '\n';
    std::cout << "PERDUS " << lost << '\n';
    std::cout << "TAUX " << (hundredths / 100) << '.' << std::setw(2)
              << std::setfill('0') << (hundredths % 100) << std::setfill(' ')
              << '\n';
    std::cout << "RAFALE " << longestRun << '\n';
    std::cout << "SILENCE " << silence << '\n';
    std::cout << "VERDICT " << verdict << '\n';
    return 0;
}
