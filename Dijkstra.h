#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "GraphTypes.h"

struct DijkstraResult {
    std::vector<int> distances;
    std::vector<int> path; // Vertex indices from source to destination.
    bool pathExists;
};

class Dijkstra {
public:
    // Finds shortest distances from source and reconstructs the path to destination.
    DijkstraResult run(const RoadGraph& graph, int source, int destination);
};

#endif
