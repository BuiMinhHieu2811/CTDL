#include "spanning_tree.h"

#include <algorithm>
#include <queue>

void SpanningTree::add(int u, int v, double weight) {
    edges.push_back({u, v, weight});
    total_weight += weight;
}

TreeMetrics measure(const SpanningTree& tree, const DroneGraph& g) {
    TreeMetrics m;
    std::vector<std::vector<int>> adj(g.size());
    for (const TreeEdge& e : tree.edges) {
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
        m.total_distance += g.distance(e.u, e.v);
    }
    for (const auto& neighbors : adj) {
        m.degree.push_back((int)neighbors.size());
        m.max_degree = std::max(m.max_degree, m.degree.back());
    }

    // Duyệt theo chiều rộng từ drone chỉ huy để đếm số chặng
    std::vector<int> depth(g.size(), -1);
    std::queue<int> waiting;
    depth[g.root] = 0;
    waiting.push(g.root);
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
