#include "kruskal.h"

#include <algorithm>
#include <vector>

#include "disjoint_set.h"
#include "timer.h"

SpanningTree kruskal(const DroneGraph& g) {
    Timer timer;
    SpanningTree tree;

    std::vector<TreeEdge> edges;
    for (int u = 0; u < g.size(); u++) {
        for (const Neighbor& e : g.adj[u]) {
            if (u < e.to) edges.push_back({u, e.to, e.weight});
        }
    }
    std::sort(edges.begin(), edges.end(),
              [](const TreeEdge& a, const TreeEdge& b) { return a.weight < b.weight; });

    DisjointSet groups(g.size());
    for (const TreeEdge& e : edges) {
        if (groups.unite(e.u, e.v)) tree.add(e.u, e.v, e.weight);   // không tạo vòng thì nhận
    }
    tree.ms = timer.ms();
    return tree;
}
