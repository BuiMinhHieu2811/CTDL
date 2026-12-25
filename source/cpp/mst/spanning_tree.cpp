#include "spanning_tree.h"

#include <algorithm>
#include <queue>

void addEdge(SpanningTree& T, int u, int v, double weight) {
    T.edges.push_back({u, v, weight});
    T.total_weight += weight;
}

TreeMetrics measure(const SpanningTree& T, const DroneGraph& G) {
    TreeMetrics m;
    std::vector<std::vector<int>> adj(numDrones(G));
    for (const TreeEdge& e : T.edges) {
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
        m.total_distance += distanceBetween(G, e.u, e.v);
    }
    for (const auto& neighbors : adj) {
        m.degree.push_back((int)neighbors.size());
        m.max_degree = std::max(m.max_degree, m.degree.back());
    }

    // Duyệt theo chiều rộng từ drone chỉ huy để đếm số chặng
    std::vector<int> depth(numDrones(G), -1);
    std::queue<int> waiting;
    depth[G.root] = 0;
    waiting.push(G.root);
    while (!waiting.empty()) {
        int u = waiting.front();
        waiting.pop();
        m.reached++;
        m.max_depth = std::max(m.max_depth, depth[u]);
        for (int v : adj[u]) {
            if (depth[v] == -1) {
                depth[v] = depth[u] + 1;
                waiting.push(v);
            }
        }
    }
    return m;
}
