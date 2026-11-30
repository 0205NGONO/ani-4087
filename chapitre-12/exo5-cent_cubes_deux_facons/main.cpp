#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int eyes, limit, cost;
    cin >> eyes >> limit >> cost;
    int n;
    cin >> n;

    if (n == 0) {
        cout << "AUCUN GROUPE\n";
        cout << "UN_PAR_UN 0 CPU 0\n";
        cout << "INSTANCIE 0 CPU 0\n";
        cout << "GAIN 0\n";
        return 0;
    }

    vector<string> meshes, materials;
    vector<int> counts;
    for (int i = 0; i < n; ++i) {
        string mesh, material;
        cin >> mesh >> material;
        int g = 0;
        for (; g < static_cast<int>(meshes.size()); ++g) {
            if (meshes[g] == mesh && materials[g] == material) break;
        }
        if (g == static_cast<int>(meshes.size())) {
            meshes.push_back(mesh);
            materials.push_back(material);
            counts.push_back(1);
        } else {
            ++counts[g];
        }
    }

    long long packets = 0;
    for (int g = 0; g < static_cast<int>(meshes.size()); ++g) {
        int k = (counts[g] + limit - 1) / limit;
        cout << "GROUPE " << meshes[g] << ' ' << materials[g] << ' ' << counts[g]
             << " ORDRES " << k << '\n';
        packets += k;
    }
    long long one = static_cast<long long>(eyes) * n;
    long long instanced = static_cast<long long>(eyes) * packets;
    cout << "UN_PAR_UN " << one << " CPU " << one * cost << '\n';
    cout << "INSTANCIE " << instanced << " CPU " << instanced * cost << '\n';
    cout << "GAIN " << (one - instanced) * cost << '\n';
}
