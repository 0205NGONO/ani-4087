#include <cctype>
#include <cstdio>
#include <iostream>
#include <string>

using namespace std;

int readInteger(const string& s) {
    size_t p = 0;
    while (p < s.size() && isspace(static_cast<unsigned char>(s[p]))) ++p;
    int sign = 1;
    if (p < s.size() && (s[p] == '+' || s[p] == '-')) {
        if (s[p] == '-') sign = -1;
        ++p;
    }
    long long value = 0;
    bool digit = false;
    while (p < s.size() && isdigit(static_cast<unsigned char>(s[p]))) {
        digit = true;
        value = value * 10 + (s[p] - '0');
        ++p;
    }
    if (!digit) return 0;
    return static_cast<int>(sign * value);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string backend, loader, pose;
    int hz, latency;
    string halfRate, depth, listExt;
    cin >> backend >> hz >> halfRate >> depth >> listExt >> latency;
    cin.ignore();
    getline(cin, loader);
    getline(cin, pose);

    int yaw = 0, pitch = 0, x = 0, y = 1700, z = 0;
    if (pose.rfind("FIXE", 0) == 0) {
        size_t p = 5;
        sscanf(pose.c_str() + p, "%d %d %d %d %d", &yaw, &pitch, &x, &y, &z);
    }
    bool fixed = pose.rfind("FIXE", 0) == 0;

    int m;
    cin >> m;
    cin.ignore();
    int applied = 0, ignored = 0;
    for (int i = 0; i < m; ++i) {
        string line;
        getline(cin, line);
        size_t eq = line.find('=');
        if (eq == string::npos) continue;
        string name = line.substr(0, eq);
        string value = line.substr(eq + 1);
        if (value.empty()) {
            ++ignored;
            continue;
        }
        bool appliedThis = true;
        if (name == "NK_XR_BACKEND") {
            if (value == "openxr") backend = "OPENXR";
            else appliedThis = false;
        } else if (name == "NK_XR_HZ") {
            hz = readInteger(value);
        } else if (name == "NK_XR_HALF_RATE") {
            halfRate = (!value.empty() && value[0] == '0') || value == "false" ? "NON" : "OUI";
        } else if (name == "NK_XR_DEPTH_LAYER") {
            depth = (!value.empty() && value[0] == '0') || value == "false" ? "NON" : "OUI";
        } else if (name == "NK_XR_LIST_EXT") {
            listExt = (!value.empty() && value[0] == '0') || value == "false" ? "NON" : "OUI";
        } else if (name == "NK_XR_OPENXR_LOADER") {
            loader = value;
        } else if (name == "NK_XR_SIM_LATENCY_MS") {
            latency = readInteger(value);
        } else if (name == "NK_XR_SIM_POSE") {
            size_t p = 0;
            int nums[5];
            int count = 0;
            while (p < value.size() && count < 5) {
                while (p < value.size() && (value[p] == ',' || isspace(static_cast<unsigned char>(value[p])))) ++p;
                size_t start = p;
                if (p < value.size() && (value[p] == '+' || value[p] == '-')) ++p;
                size_t digits = p;
                while (p < value.size() && isdigit(static_cast<unsigned char>(value[p]))) ++p;
                if (p == digits) break;
                nums[count++] = stoi(value.substr(start, p - start));
            }
            if (count == 5) {
                yaw = nums[0]; pitch = nums[1]; x = nums[2]; y = nums[3]; z = nums[4];
                fixed = true;
            } else appliedThis = false;
        } else {
            appliedThis = false;
        }
        if (appliedThis) ++applied;
        else ++ignored;
    }

    cout << "BACKEND " << backend << '\n';
    cout << "HZ " << hz << '\n';
    cout << "DEMI " << halfRate << '\n';
    cout << "PROFONDEUR " << depth << '\n';
    cout << "LISTE " << listExt << '\n';
    cout << "LOADER " << loader << '\n';
    cout << "LATENCE " << latency << '\n';
    if (fixed) cout << "POSE FIXE " << yaw << ' ' << pitch << ' ' << x << ' ' << y << ' ' << z << '\n';
    else cout << "POSE LIBRE\n";
    cout << "APPLIQUEES " << applied << '\n';
    cout << "IGNOREES " << ignored << '\n';
}
