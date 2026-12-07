#ifndef GRAPH_TYPES_H
#define GRAPH_TYPES_H

#include <string>
#include <vector>
#include <utility>

// Shared constant used for unreachable distances.
const int INF = 1000000000;

// One undirected road / candidate infrastructure link.
struct Edge {
    int from;
    int to;
    int weight;
};

// Shared graph representation.
// Vertices are numbered from 0 to locationNames.size() - 1.
struct RoadGraph {
    std::vector<std::string> locationNames;
    std::vector<Edge> edges;
    std::vector<std::vector<std::pair<int, int> > > adjacencyList;
};

// One delivery order for the Knapsack module.
struct Order {
    std::string id;
    int weight;
    int profit;
};

#endif
