#include "dijkstra.h"

#include <queue>
#include <utility>

const int INF = 1'000'000'000;


int dijkstra(const std::vector<std::vector<std::pair<int, int>>>& e,
             int s, int f) {
    auto d = std::vector<int>(e.size(), INF);
    d[s] = 0;
    std::priority_queue<std::pair<int, int>> q;
    q.push({0, s});
    while (!q.empty()) {
        auto p = q.top();
        q.pop();
        int u = p.second, cost = -p.first;
        if (d[u] != cost) {
            continue;
        }
        if (u == f) {
            return cost;
        }
        for (const auto [v, w]: e[u]) {
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                q.push({-d[v], v});
            }
        }
    }
    return -1;
}
