#include "MinimumSpanningTree.h"

MSTResult MinimumSpanningTree::run(const RoadGraph& graph) {
    MSTResult result;
    result.totalCost = 0;
    result.spanningTreeExists = false;

    // TODO: Implement Kruskal's algorithm.
    // Use Disjoint Set Union (Union-Find) to detect cycles.
    // A spanning tree exists when the graph has V - 1 selected edges.
    return result;
}
