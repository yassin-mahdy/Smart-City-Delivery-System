#include "MinimumSpanningTree.h"

#include <algorithm>
#include <vector>

namespace {

// Disjoint Set Union (Union-Find) with path compression and union by rank.
class DisjointSet {
public:
    explicit DisjointSet(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    // Returns false when a and b are already in the same set (would form a cycle).
    bool unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);

        if (ra == rb) {
            return false;
        }

        if (rank[ra] < rank[rb]) {
            std::swap(ra, rb);
        }
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) {
            rank[ra]++;
        }
        return true;
    }

private:
    std::vector<int> parent;
    std::vector<int> rank;
};

bool edgeLess(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

} // namespace

MSTResult MinimumSpanningTree::run(const RoadGraph& graph) {
    MSTResult result;
    result.totalCost = 0;
    result.spanningTreeExists = false;

    // Number of locations (vertices).
    int n = (int)graph.locationNames.size();

    // Handle empty graph.
    if (n <= 0) {
        return result;
    }

    // Step 1: Copy valid edges (ignore invalid vertices, self-loops, negative costs).
    std::vector<Edge> edges;
    for (int i = 0; i < (int)graph.edges.size(); i++) {
        const Edge& e = graph.edges[i];

        if (e.from < 0 || e.from >= n || e.to < 0 || e.to >= n ||
            e.from == e.to || e.weight < 0) {
            continue;
        }
        edges.push_back(e);
    }

    // Step 2: Sort edges by installation cost (stable keeps input order on ties).
    std::stable_sort(edges.begin(), edges.end(), edgeLess);

    // Step 3: Pick the cheapest edge that does not create a cycle.
    DisjointSet dsu(n);
    long long total = 0;

    for (int i = 0; i < (int)edges.size(); i++) {
        if (dsu.unite(edges[i].from, edges[i].to)) {
            result.selectedEdges.push_back(edges[i]);
            total += edges[i].weight;

            // A spanning tree has exactly V - 1 edges.
            if ((int)result.selectedEdges.size() == n - 1) {
                break;
            }
        }
    }

    // Step 4: Spanning tree exists only if all V vertices got connected.
    result.spanningTreeExists = ((int)result.selectedEdges.size() == n - 1);
    result.totalCost = result.spanningTreeExists ? (int)total : 0;

    if (!result.spanningTreeExists) {
        result.selectedEdges.clear();
    }

    return result;
}
