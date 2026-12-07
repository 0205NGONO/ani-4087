#include <iostream>
#include <string>
#include <vector>

namespace {

bool parseInRange(const std::string& text, int minimum, int maximum, int& value) {
    if (text.empty()) {
        return false;
    }

    int parsed = 0;
    for (char character : text) {
        if (character < '0' || character > '9') {
            return false;
        }
        const int digit = character - '0';
        if (parsed > (maximum - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }

    if (parsed < minimum || parsed > maximum) {
        return false;
    }
    value = parsed;
    return true;
}

void printSetting(const std::string& key, const std::string& value, bool chosen) {
    std::cout << key << ' ' << value << (chosen ? " CHOISI\n" : " DEFAUT\n");
}

}  // namespace

int main() {
    int settingCount;
    if (!(std::cin >> settingCount)) {
        return 0;
    }

    std::string movement = "teleportation";
    std::string rotation = "crans";
    std::string angle = "30";
    std::string vignette = "modere";
    std::string speed = "2500";
    bool movementChosen = false;
    bool rotationChosen = false;
    bool angleChosen = false;
    bool vignetteChosen = false;
    bool speedChosen = false;
    std::vector<std::string> refused;
    std::vector<std::string> unknown;

    for (int i = 0; i < settingCount; ++i) {
        std::string key;
        std::string value;
        std::cin >> key >> value;

        bool accepted = false;
        if (key == "deplacement") {
            accepted = value == "teleportation" || value == "continu";
            if (accepted) {
                movement = value;
                movementChosen = true;
            }
        } else if (key == "rotation") {
            accepted = value == "crans" || value == "continue";
            if (accepted) {
                rotation = value;
                rotationChosen = true;
            }
        } else if (key == "angle") {
            int parsed = 0;
            accepted = parseInRange(value, 15, 90, parsed);
            if (accepted) {
                angle = std::to_string(parsed);
                angleChosen = true;
            }
        } else if (key == "vignettage") {
            accepted = value == "aucun" || value == "leger"
                || value == "modere" || value == "fort";
            if (accepted) {
                vignette = value;
                vignetteChosen = true;
            }
        } else if (key == "vitesse") {
            int parsed = 0;
            accepted = parseInRange(value, 1000, 3000, parsed);
            if (accepted) {
                speed = std::to_string(parsed);
                speedChosen = true;
            }
        } else {
            unknown.push_back(key);
        }

        if (!accepted && (key == "deplacement" || key == "rotation"
                          || key == "angle" || key == "vignettage"
                          || key == "vitesse")) {
            refused.push_back(key);
        }
    }

    printSetting("deplacement", movement, movementChosen);
    printSetting("rotation", rotation, rotationChosen);
    printSetting("angle", angle, angleChosen);
    printSetting("vignettage", vignette, vignetteChosen);
    printSetting("vitesse", speed, speedChosen);
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";

    std::cout << "REFUSES";
    if (refused.empty()) std::cout << " AUCUN";
    for (const std::string& key : refused) std::cout << ' ' << key;
    std::cout << '\n';

    std::cout << "INCONNUES";
    if (unknown.empty()) std::cout << " AUCUNE";
    for (const std::string& key : unknown) std::cout << ' ' << key;
    std::cout << '\n';
}
