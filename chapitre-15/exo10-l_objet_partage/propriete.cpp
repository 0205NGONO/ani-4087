#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrival;
    long long id;
    std::string action;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int messageCount = 0;
    if (!(std::cin >> messageCount)) {
        return 0;
    }
    std::vector<Message> messages(static_cast<size_t>(messageCount));
    for (Message& message : messages) {
        long long sendTime = 0;
        long long latency = 0;
        std::cin >> sendTime >> message.id >> message.action >> latency;
        message.arrival = sendTime + latency;
    }

    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message& first, const Message& second) {
                         return first.arrival < second.arrival;
                     });

    long long owner = 0;
    long long granted = 0;
    long long refused = 0;
    long long ignored = 0;

    for (const Message& message : messages) {
        if (message.action == "PRENDRE") {
            if (owner == 0) {
                owner = message.id;
                ++granted;
                std::cout << message.arrival << ' ' << message.id
                          << " PRENDRE ACCORDE\n";
            } else {
                ++refused;
                std::cout << message.arrival << ' ' << message.id
                          << " PRENDRE REFUSE\n";
            }
        } else {
            if (message.id == owner) {
                owner = 0;
                std::cout << message.arrival << ' ' << message.id
                          << " LACHER RENDU\n";
            } else {
                ++ignored;
                std::cout << message.arrival << ' ' << message.id
                          << " LACHER IGNORE\n";
            }
        }
    }
    std::cout << "ACCORDES " << granted << " REFUSES " << refused
              << " IGNORES " << ignored << '\n';
    std::cout << "PROPRIETAIRE " << owner << '\n';
    return 0;
}
