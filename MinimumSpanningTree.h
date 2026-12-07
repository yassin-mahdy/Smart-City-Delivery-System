#ifndef MINIMUM_SPANNING_TREE_H
#define MINIMUM_SPANNING_TREE_H

#include "GraphTypes.h"

struct MSTResult {
    std::vector<Edge> selectedEdges;
    int totalCost;
    bool spanningTreeExists;
};

class MinimumSpanningTree {
public:
    // Implements Kruskal's algorithm.
    MSTResult run(const RoadGraph& graph);
};

#endif
