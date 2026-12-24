#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    unsigned long long myId = 0;
    if (!(std::cin >> myId)) {
        return 0;
    }
    int packetCount = 0;
    std::cin >> packetCount;

    int received = 0;
    int mine = 0;
    int invalid = 0;

    for (int i = 1; i <= packetCount; ++i) {
        int byteCount = 0;
        std::cin >> byteCount;
        std::vector<std::string> bytes(static_cast<size_t>(byteCount));
        for (std::string& byte : bytes) {
            std::cin >> byte;
        }
        if (byteCount != 8) {
            std::cout << i << " INVALIDE\n";
            ++invalid;
            continue;
        }
        unsigned long long id = 0;
        unsigned long long counter = 0;
        for (int j = 0; j < 4; ++j) {
            const unsigned long long value =
                std::stoul(bytes[static_cast<size_t>(j)], nullptr, 16);
            id = (id << 8) | value;
        }
        for (int j = 4; j < 8; ++j) {
            const unsigned long long value =
                std::stoul(bytes[static_cast<size_t>(j)], nullptr, 16);
            counter = (counter << 8) | value;
        }
        if (id == myId) {
            std::cout << i << " SOI\n";
            ++mine;
        } else {
            std::cout << i << ' ' << id << ' ' << counter << '\n';
            ++received;
        }
    }
    std::cout << "RECUS " << received << " SOI " << mine << " INVALIDES "
              << invalid << '\n';
    return 0;
}
