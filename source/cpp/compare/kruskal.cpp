#include "kruskal.h"

#include <algorithm>
#include <vector>

#include "disjoint_sets.h"

static bool lighter(const TreeEdge& a, const TreeEdge& b) { return a.weight < b.weight; }

SpanningTree kruskal(const DroneGraph& G) {
    std::vector<TreeEdge> edges;
    for (int u = 0; u < numDrones(G); u++) {
        for (const Neighbor& e : G.adj[u]) {
            if (u < e.to) edges.push_back({u, e.to, e.weight});
        }
    }
    std::sort(edges.begin(), edges.end(), lighter);

    SpanningTree T;
    DisjointSets V = makeSets(numDrones(G));
    for (const TreeEdge& e : edges) {
        if (joinSets(V, e.u, e.v)) addEdge(T, e.u, e.v, e.weight);   // không tạo vòng thì nhận
    }
    return T;
}
