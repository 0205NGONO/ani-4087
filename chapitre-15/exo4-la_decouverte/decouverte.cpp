#include <iostream>
#include <string>
#include <vector>

struct Host {
    std::string ip;
    std::string code;
    long long last;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long delay = 0;
    if (!(std::cin >> delay)) {
        return 0;
    }
    int eventCount = 0;
    std::cin >> eventCount;

    std::vector<Host> hosts;
    long long arrivals = 0;
    long long departures = 0;

    for (int i = 0; i < eventCount; ++i) {
        long long now = 0;
        std::string kind;
        std::cin >> now >> kind;

        for (size_t j = 0; j < hosts.size();) {
            if (now - hosts[j].last > delay) {
                std::cout << now << " PARTI " << hosts[j].ip << ' '
                          << hosts[j].code << '\n';
                hosts.erase(hosts.begin() + static_cast<long long>(j));
                ++departures;
            } else {
                ++j;
            }
        }

        if (kind == "BALISE") {
            std::string ip;
            std::string code;
            std::cin >> ip >> code;
            bool found = false;
            for (Host& host : hosts) {
                if (host.ip == ip && host.code == code) {
                    host.last = now;
                    found = true;
                    break;
                }
            }
            if (!found) {
                hosts.push_back(Host{ip, code, now});
                ++arrivals;
            }
        } else {
            if (hosts.empty()) {
                std::cout << now << " VIDE\n";
            } else {
                for (const Host& host : hosts) {
                    std::cout << now << " HOTE " << host.ip << ' ' << host.code
                              << ' ' << (now - host.last) << '\n';
                }
            }
        }
    }
    std::cout << "ARRIVEES " << arrivals << " PARTIS " << departures << '\n';
    return 0;
}
