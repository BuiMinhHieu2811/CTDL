#include "repair.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>

#include "binomial_heap.h"
#include "disjoint_sets.h"

RepairResult repairTree(const DroneGraph& G, const SpanningTree& old_tree, const std::vector<char>& failed) {
    RepairResult R;
    int n = numDrones(G);
    DisjointSets V = makeSets(n);

    // Bước 1: giữ lại các cạnh cũ mà cả hai đầu đều còn sống
    for (const TreeEdge& e : old_tree.edges) {
        if (!failed[e.u] && !failed[e.v]) {
            addEdge(R.T, e.u, e.v, e.weight);
            joinSets(V, e.u, e.v);
        }
    }
    int alive = 0;
    for (int v = 0; v < n; v++) {
        if (!failed[v]) alive++;
    }
    R.kept_edges = R.T.edges.size();
    R.pieces = alive - R.kept_edges;    // rừng có k cạnh trên m đỉnh thì gồm m - k cây

    // Bước 2: bỏ mọi cạnh nối hai mảnh khác nhau vào đống nhị thức
    BinomialHeap H = MAKE_BINOMIAL_HEAP();
    std::vector<TreeEdge> edge;
    for (int u = 0; u < n; u++) {
        if (failed[u]) continue;
        for (const Neighbor& e : G.adj[u]) {
            if (u < e.to && !failed[e.to] && findSet(V, u) != findSet(V, e.to)) {
                BINOMIAL_HEAP_INSERT(H, newNode(e.weight, edge.size()));
                edge.push_back({u, e.to, e.weight});
            }
        }
    }

    // Bước 3: rút dần cạnh nhẹ nhất cho tới khi các mảnh dính lại thành một
    while ((int)R.new_edges.size() < R.pieces - 1 && H.head != NIL) {
        BinomialNode* x = BINOMIAL_HEAP_EXTRACT_MIN(H);
        TreeEdge e = edge[x->id];
        delete x;
        if (joinSets(V, e.u, e.v)) {
            addEdge(R.T, e.u, e.v, e.weight);
            R.new_edges.push_back(e);
        }
    }
    freeHeap(H);
    return R;
}

DroneGraph removeFailed(const DroneGraph& G, const std::vector<char>& failed) {
    DroneGraph rest = makeGraph(G.drones, G.radio_range, G.weight_model, G.beta);
    for (int u = 0; u < numDrones(G); u++) {
        for (const Neighbor& e : G.adj[u]) {
            if (u < e.to && !failed[u] && !failed[e.to]) addEdge(rest, u, e.to);
        }
    }
    return rest;
}

std::vector<int> pickFailedDrones(int n, double percent, unsigned seed) {
    int how_many = std::max(1, (int)std::round(n * percent));
    std::vector<int> ids(n - 1);
    std::iota(ids.begin(), ids.end(), 1);          // 1, 2, ..., n-1
    std::mt19937 rng(seed);
    std::shuffle(ids.begin(), ids.end(), rng);
    ids.resize(std::min(how_many, n - 1));
    return ids;
}

std::vector<char> markFailed(int n, const std::vector<int>& failed_ids) {
    std::vector<char> failed(n, false);
    for (int id : failed_ids) failed[id] = true;
    return failed;
}
