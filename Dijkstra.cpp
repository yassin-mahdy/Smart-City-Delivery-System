
#include "Dijkstra.h"

#include <queue>
#include <vector>
#include <utility>
#include <functional>
#include <algorithm>

DijkstraResult Dijkstra::run(
    const RoadGraph& graph,
    int source,
    int destination
) {
    DijkstraResult result;

    // Number of vertices.
    int n = (int)graph.locationNames.size();

    // Step 1: Initialize result.
    result.distances.assign(n, INF);
    result.path.clear();
    result.pathExists = false;

    // Parent array for path reconstruction.
    std::vector<int> parent(n, -1);

    // Step 2: Validate source and destination.
    if (source < 0 || source >= n ||
        destination < 0 || destination >= n ||
        graph.adjacencyList.size() != (size_t)n) {
        return result;
    }

    // Step 3: Create a Min-Heap.
    // Each element contains (distance, vertex).
    std::priority_queue<
        std::pair<int, int>,
        std::vector<std::pair<int, int> >,
        std::greater<std::pair<int, int> >
    > pq;

    // Step 4: Set source distance to zero.
    result.distances[source] = 0;

    pq.push(std::make_pair(0, source));

    // Step 5: Process vertices.
    while (!pq.empty()) {

        int d = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        // Ignore outdated priority queue entries.
        if (d != result.distances[u]) {
            continue;
        }

        // Explore all neighbors of current vertex.
        for (int j = 0;
             j < (int)graph.adjacencyList[u].size();
             j++) {

            int v = graph.adjacencyList[u][j].first;
            int w = graph.adjacencyList[u][j].second;

            // Ignore invalid neighbors or negative weights.
            if (v < 0 || v >= n || w < 0) {
                continue;
            }

            // Calculate new distance safely.
            long long newDistance = (long long)d + w;

            // Relaxation.
            if (newDistance < result.distances[v] &&
                newDistance < INF) {

                result.distances[v] = (int)newDistance;

                // Update parent.
                parent[v] = u;

                // Push improved distance into Min-Heap.
                pq.push(
                    std::make_pair(result.distances[v], v)
                );
            }
        }
    }

    // Step 6: Check if destination is reachable.
    if (result.distances[destination] == INF) {
        return result;
    }

    // Step 7: Reconstruct shortest path.
    result.pathExists = true;

    int current = destination;

    while (current != -1) {

        result.path.push_back(current);

        current = parent[current];
    }

    // Reverse path to get source -> destination.
    std::reverse(
        result.path.begin(),
        result.path.end()
    );

    return result;
}
