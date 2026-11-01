#include "dijkstra.h"

#include <iostream>

int main() {
    int n, m, s, f;
    if (!(std::cin >> n >> m >> s >> f)) {
        return 1;
    }

    std::vector<std::vector<std::pair<int, int>>> graph(n);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        if (!(std::cin >> u >> v >> w)) {
            return 1;
        }
        graph[u].push_back({v, w});
    }

    std::cout << dijkstra(graph, s, f) << '\n';
}
