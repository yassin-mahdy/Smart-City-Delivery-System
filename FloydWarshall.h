#ifndef FLOYD_WARSHALL_H
#define FLOYD_WARSHALL_H

#include "GraphTypes.h"

class FloydWarshall {
public:
    // Returns the all-pairs shortest-distance matrix.
    // Uses INF for unreachable pairs and 0 on the diagonal.
    std::vector<std::vector<int> > run(const RoadGraph& graph);

    // Displays the all-pairs shortest-distance matrix using location names.
    void displayMatrix(
        const RoadGraph& graph,
        const std::vector<std::vector<int> >& matrix
    ) const;
};

#endif
