#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <cstdint>
#include <utility>


using namespace std;

struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        uint64_t packed = (static_cast<uint64_t>(static_cast<uint32_t>(p.first)) << 32) |
                           static_cast<uint32_t>(p.second);
        return std::hash<uint64_t>{}(packed);
    }
};


int main() {
    ifstream f("input6.txt");

    unordered_set<int> vertices;

    string line;

    unordered_map<int, unordered_set<int>> adj;
    unordered_map<int, int> deg;
    array<unordered_set<int>, 5> degList;

    while (getline(f, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            break;
        }

        istringstream iss(line);
        
        int u;
        iss >> u;
        vertices.insert(u);

        char delim;
        iss >> delim;

        int v;
        while (iss >> v) {
            vertices.insert(v);
            adj[u].insert(v);
            adj[v].insert(u);
            ++deg[u];
            ++deg[v];

            iss >> delim;
        }
    }

    int origin;

    for (const auto& v: vertices) {
        if (deg[v] == 2) {
            origin = v;
            break;
        }
    }

    int n = int(sqrt(vertices.size()));
    vector<vector<int>> grid(n, vector<int>(n, -1));
    unordered_map<int, int> x, y;

    grid[0][0] = origin;
    x[origin] = 0;
    y[origin] = 0;

    unordered_set<int> layer, prev, visited;
    layer.insert(origin);
    int cur = origin;
    int yc = 0;
    do {
        for (const auto& v: adj[cur]) {
            if (deg[v] <= 3 && !layer.contains(v)) {
                layer.insert(v);
                x[v] = 0;
                y[v] = ++yc;
                grid[0][yc] = v;

                cur = v;
                break;
            }
        }
    } while (deg[cur] == 3);

    while (!layer.empty()) {
        visited.insert(layer.begin(), layer.end());
        swap(layer, prev);
        layer.clear();
        for (auto u: prev) {
            for (auto v: adj[u]) {
                if (!visited.contains(v)) {
                    layer.insert(v);
                    grid[x[u] + 1][y[u]] = v;
                    x[v] = x[u] + 1;
                    y[v] = y[u];
                }
            }
        }
    }

    array<pair<int, int>, 3> coord = {{{47, 30}, {29, 59}, {56, 35}}};
    int target = 2026;
    array<unordered_set<pair<int, int>, PairHash>, 3> candidates;

    for (int i = 1; i <= 3; ++i) {
        int dx = x[target] - x[i];
        int dy = y[target] - y[i];
        for (int delta_x: {dx, -dx}) {
            for (int delta_y: {dy, -dy}) {
                candidates[i - 1].insert({coord[i - 1].first + delta_x, coord[i - 1].second + delta_y});
                candidates[i - 1].insert({coord[i - 1].first + delta_y, coord[i - 1].second + delta_x});
            }
        }
    }

    for (const auto& p: candidates[0]) {
        if (candidates[1].contains(p) && candidates[2].contains(p)) {
            cout << p.first << ' ' << p.second << '\n';
        }
    }

}


