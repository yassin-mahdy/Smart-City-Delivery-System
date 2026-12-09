
#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "GraphTypes.h"

struct DijkstraResult {
    std::vector<int> distances;
    std::vector<int> path;
    bool pathExists;
};

class Dijkstra {
public:
    // Calculates shortest distances and reconstructs
    // the path from source to destination.
    DijkstraResult run(
        const RoadGraph& graph,
        int source,
        int destination
    );
};

#endif
