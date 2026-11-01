#pragma once

#include <utility>
#include <vector>

// Each adjacency entry is (destination, nonnegative weight).
// Returns -1 if finish is unreachable. Vertices must be valid graph indices.
int dijkstra(const std::vector<std::vector<std::pair<int, int>>>& graph,
             int start, int finish);
