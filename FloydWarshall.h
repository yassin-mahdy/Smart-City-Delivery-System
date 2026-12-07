#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

#include "GraphTypes.h"

class FloydWarshall {
public:
    // Returns the all-pairs shortest-distance matrix.
    std::vector<std::vector<int> > run(const RoadGraph& graph);
};

#endif
