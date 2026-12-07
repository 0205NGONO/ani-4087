#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Event {
    int time;
    std::string type;
    std::string detail;
};

struct Segment {
    int start;
    int end;
    std::string kind;
    std::string risk;
};

std::string riskFor(const std::string& kind) {
    if (kind == "TETE" || kind == "MARCHE") return "NUL";
    if (kind == "CONSTANTE") return "FAIBLE";
    if (kind == "ACCELERE" || kind == "VERTICAL") return "FORT";
    return "TRES_FORT";
}

int main() {
    int duration;
    int eventCount;
    if (!(std::cin >> duration >> eventCount)) {
        return 0;
    }

    std::vector<Event> events(eventCount);
    std::vector<int> movementIndices;
    int firstSignIndex = -1;
    for (int i = 0; i < eventCount; ++i) {
        std::cin >> events[i].time >> events[i].type >> events[i].detail;
        if (events[i].type == "MOUVEMENT") {
            movementIndices.push_back(i);
        } else if (firstSignIndex == -1) {
            firstSignIndex = i;
        }
    }

    std::vector<Segment> segments;
    for (std::size_t i = 0; i < movementIndices.size(); ++i) {
        const Event& movement = events[movementIndices[i]];
        const int end = i + 1 < movementIndices.size()
            ? events[movementIndices[i + 1]].time
            : duration;
        segments.push_back(
            {movement.time, end, movement.detail, riskFor(movement.detail)});
    }

    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    } else {
        for (const Segment& segment : segments) {
            std::cout << "SEGMENT " << segment.start << ' ' << segment.end
                      << ' ' << segment.kind << ' ' << segment.risk << '\n';
        }
    }

    int stopTime = duration;
    if (firstSignIndex == -1) {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    } else {
        const Event& sign = events[firstSignIndex];
        stopTime = sign.time;
        std::cout << "PREMIER_SIGNE " << sign.time << ' ' << sign.detail << '\n';
    }
    std::cout << "ARRET " << stopTime << '\n';

    int conflict = 0;
    for (const Segment& segment : segments) {
        if (segment.risk != "FORT" && segment.risk != "TRES_FORT") {
            continue;
        }
        const int overlapEnd = std::min(segment.end, stopTime);
        if (overlapEnd > segment.start) {
            conflict += overlapEnd - segment.start;
        }
    }

    std::cout << "CONFLIT " << conflict << '\n';
    std::cout << "DE_TROP " << duration - stopTime << '\n';
}
