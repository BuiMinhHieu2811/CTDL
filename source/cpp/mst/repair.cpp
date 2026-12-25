#include "repair.h"

#include "binomial_heap.h"
#include "disjoint_set.h"
#include "prim.h"
#include "timer.h"

RepairResult repairTree(const DroneGraph& g, const SpanningTree& old_tree,
                        const std::vector<int>& failed_ids) {
    RepairResult r;
    int n = g.size();
    std::vector<bool> failed(n, false);
    for (int id : failed_ids) failed[id] = true;
    int alive = 0;
    for (int v = 0; v < n; v++) alive += !failed[v];

    // ----- Cách 1: khôi phục cục bộ -----
    Timer timer;

    // Giữ lại các cạnh cũ mà cả hai đầu đều còn sống
    DisjointSet groups(n);
    for (const TreeEdge& e : old_tree.edges) {
        if (!failed[e.u] && !failed[e.v]) {
            r.repaired.add(e.u, e.v, e.weight);
            groups.unite(e.u, e.v);
        }
    }
    r.kept_edges = (int)r.repaired.edges.size();
    r.pieces = alive - r.kept_edges;    // rừng có k cạnh trên m đỉnh thì gồm m - k cây

    // Bỏ mọi cạnh nối hai mảnh khác nhau vào đống nhị thức
    BinomialHeap bridges;
    std::vector<TreeEdge> edge;
    for (int u = 0; u < n; u++) {
        if (failed[u]) continue;
        for (const Neighbor& e : g.adj[u]) {
            if (u < e.to && !failed[e.to] && groups.find(u) != groups.find(e.to)) {
                bridges.insert(e.weight, (int)edge.size());
                edge.push_back({u, e.to, e.weight});
            }
        }
    }

    // Rút dần cạnh nhẹ nhất cho tới khi các mảnh dính lại thành một
    while ((int)r.new_edges.size() < r.pieces - 1 && !bridges.empty()) {
        TreeEdge e = edge[bridges.extractMin().id];
        if (groups.unite(e.u, e.v)) {
            r.repaired.add(e.u, e.v, e.weight);
            r.new_edges.push_back(e);
        }
    }
    r.repaired.ms = timer.ms();

    for (int v = 0; v < n; v++) {
        if (!failed[v] && groups.find(v) == groups.find(g.root)) r.reconnected++;
    }

    // ----- Cách 2: chạy lại Prim trên đồ thị chỉ còn các drone sống -----
    DroneGraph rest(g.drones, g.radio_range, g.weight_model, g.beta);
    for (int u = 0; u < n; u++) {
        for (const Neighbor& e : g.adj[u]) {
            if (u < e.to && !failed[u] && !failed[e.to]) rest.addEdge(u, e.to);
        }
    }
    r.recomputed = prim<BinomialHeap>(rest);
    return r;
}
