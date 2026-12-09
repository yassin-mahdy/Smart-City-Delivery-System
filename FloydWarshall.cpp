#include "FloydWarshall.h"

#include <cstddef>
#include <iostream>
#include <vector>

std::vector<std::vector<int> > FloydWarshall::run(const RoadGraph& graph) {
    // Number of locations (vertices).
    int n = (int)graph.locationNames.size();

    // Handle empty graph.
    if (n <= 0) {
        return std::vector<std::vector<int> >();
    }

    // Step 1: Initialize the n x n distance matrix with INF.
    std::vector<std::vector<int> > dist(n, std::vector<int>(n, INF));

    // Distance from any location to itself is 0.
    for (int i = 0; i < n; i++) {
        dist[i][i] = 0;
    }

    // Step 2: Fill in direct road weights from the undirected edge list.
    for (int i = 0; i < (int)graph.edges.size(); i++) {
        int u = graph.edges[i].from;
        int v = graph.edges[i].to;
        int w = graph.edges[i].weight;

        // Ignore invalid vertices or negative weights.
        if (u < 0 || u >= n || v < 0 || v >= n || w < 0) {
            continue;
        }

        // Keep the cheapest direct road in case of parallel edges.
        if (w < dist[u][v]) {
            dist[u][v] = w;
        }
        if (w < dist[v][u]) {
            dist[v][u] = w;
        }
    }

    // Also inspect the adjacency list in case a caller populated only adjacencyList.
    if (graph.adjacencyList.size() == (size_t)n) {
        for (int u = 0; u < n; u++) {
            for (int j = 0; j < (int)graph.adjacencyList[u].size(); j++) {
                int v = graph.adjacencyList[u][j].first;
                int w = graph.adjacencyList[u][j].second;

                if (v < 0 || v >= n || w < 0) {
                    continue;
                }

                if (w < dist[u][v]) {
                    dist[u][v] = w;
                }
            }
        }
    }

    // Step 3: Floyd-Warshall dynamic programming relaxation.
    // Consider each vertex k as an intermediate vertex between i and j.
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            // Skip unreachable prefix i -> k.
            if (dist[i][k] == INF) {
                continue;
            }

            for (int j = 0; j < n; j++) {
                // Skip unreachable suffix k -> j.
                if (dist[k][j] == INF) {
                    continue;
                }

                // Compute candidate path cost safely to avoid integer overflow.
                long long throughK = (long long)dist[i][k] + dist[k][j];

                if (throughK < dist[i][j] && throughK < INF) {
                    dist[i][j] = (int)throughK;
                }
            }
        }
    }

    return dist;
}

void FloydWarshall::displayMatrix(
    const RoadGraph& graph,
    const std::vector<std::vector<int> >& matrix
) const {
    int n = (int)graph.locationNames.size();

    if (n <= 0 || matrix.size() != (size_t)n) {
        return;
    }

    std::cout << "\nFloyd-Warshall matrix:\n";
    std::cout << "      ";

    for (int i = 0; i < n; i++) {
        std::cout << graph.locationNames[i] << "   ";
    }
    std::cout << "\n";

    for (int i = 0; i < n; i++) {
        std::cout << graph.locationNames[i] << "     ";

        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == INF) {
                std::cout << "INF";
            } else {
                std::cout << matrix[i][j];
            }
            std::cout << "   ";
        }
        std::cout << "\n";
    }
}
