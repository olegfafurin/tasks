#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>
#include <unordered_set>

using namespace std;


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

    for (const auto& v: vertices) {
        degList[deg[v]].insert(v);
    }

    unordered_set<int> layer, prev, visited;
    for (int d = 2; d < 4; ++d) {
        layer.insert(degList[d].begin(), degList[d].end());
    }
    while (layer.size() > 1) {
        cout << "layer size: " << layer.size() << '\n';
        visited.insert(layer.begin(), layer.end());
        swap(layer, prev);
        layer.clear();
        for (auto u: prev) {
            for (auto v: adj[u]) {
                if (!visited.contains(v)) {
                    layer.insert(v);
                }
            }
        }
    }
    if (layer.empty()) {
        cout << "Error: the last layer should be one element";
    } else {
        cout << *layer.begin() << '\n';
    }

}
