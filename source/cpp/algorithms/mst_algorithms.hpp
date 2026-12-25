#pragma once

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <queue>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "../core/binary_heap.hpp"
#include "../core/binomial_heap.hpp"
#include "../core/dsu.hpp"
#include "../core/fibonacci_heap.hpp"
#include "../core/heap_stats.hpp"
#include "../core/timer.hpp"
#include "../graph/drone_swarm.hpp"

namespace drone_mst {

// Cau truc canh trong dong nhi thuc (Slide 37: struct BinomialEdge)
struct BinomialEdgeData {
    int u = 0;
    int v = 0;
    double distance = 0.0;
};

struct TraceStep {
    int step = 0;
    int extracted_u = -1;
    int parent_u = -1;
    double edge_weight = 0.0;
    std::vector<int> decreased_neighbors;
    size_t heap_size = 0;
    std::string binomial_forest_json;
};

struct MSTResult {
    std::string algorithm;
    int num_vertices = 0;
    size_t num_edges = 0;
    int root_id = 0;
    std::vector<int> parent;
    std::vector<UndirectedEdge> mst_edges;
    double total_weight = 0.0;
    double total_distance = 0.0;
    int max_hop_depth = 0;
    int max_degree = 0;
    int connected_vertices = 0;
    bool is_connected = true;
    double elapsed_ms = 0.0;
    HeapStats stats;
    std::vector<TraceStep> trace;
};

inline void compute_tree_metrics(MSTResult& res, int n, int root_id) {
    res.num_vertices = n;
    res.root_id = root_id;
    std::vector<std::vector<int>> tree_adj(n);
    for (const auto& e : res.mst_edges) {
        tree_adj[e.u].push_back(e.v);
        tree_adj[e.v].push_back(e.u);
    }

    int max_deg = 0;
    for (int i = 0; i < n; ++i) {
        if (static_cast<int>(tree_adj[i].size()) > max_deg) {
            max_deg = static_cast<int>(tree_adj[i].size());
        }
    }
    res.max_degree = max_deg;

    // BFS tu drone goc tinh max_hop_depth va so dinh ket noi duoc toi goc
    std::vector<int> dist(n, -1);
    std::queue<int> q;
    if (root_id >= 0 && root_id < n) {
        dist[root_id] = 0;
        q.push(root_id);
    }
    int visited = 0;
    int max_d = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        visited++;
        if (dist[u] > max_d) max_d = dist[u];
        for (int v : tree_adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    res.max_hop_depth = max_d;
    res.connected_vertices = visited;
    res.is_connected = (visited == n);
}

// ============================================================================
// 1. THUAT TOAN CHINH: PRIM + BINOMIAL HEAP (Slides 3-4, 15-36)
// ============================================================================
template <bool CacheMin = false>
inline MSTResult prim_binomial_heap(const DroneGraph& g, bool record_trace = false) {
    HighResTimer timer;
    timer.start();

    const int n = g.num_vertices();
    const int r = g.root_id;
    const double INF = std::numeric_limits<double>::infinity();

    MSTResult res;
    res.algorithm = CacheMin ? "prim_binomial_cached" : "prim_binomial";
    res.num_edges = g.num_edges;
    res.parent.assign(n, -1);
    if (n == 0) return res;

    std::vector<double> key(n, INF);
    std::vector<double> edge_dist(n, 0.0);
    std::vector<bool> in_mst(n, false);
    std::vector<BinomialNode<int>*> node_ptr(n, nullptr);

    IntPosMap pos_map(&node_ptr);
    BinomialHeap<int, IntPosMap, CacheMin> Q(pos_map);

    key[r] = 0.0;
    for (int v = 0; v < n; ++v) {
        Q.insert(key[v], v);
    }

    if (record_trace) {
        TraceStep s0;
        s0.step = 0;
        s0.extracted_u = -1;
        s0.parent_u = -1;
        s0.edge_weight = 0.0;
        s0.heap_size = Q.size();
        s0.binomial_forest_json = Q.export_forest_json();
        res.trace.push_back(std::move(s0));
    }

    int step_idx = 0;
    while (!Q.empty()) {
        auto min_item = Q.extract_min();
        double u_key = min_item.first;
        int u = min_item.second;
        in_mst[u] = true;

        if (res.parent[u] != -1 && !std::isinf(u_key)) {
            res.mst_edges.push_back({res.parent[u], u, u_key, edge_dist[u]});
            res.total_weight += u_key;
            res.total_distance += edge_dist[u];
        }

        std::vector<int> decreased;
        if (!std::isinf(u_key)) {
            for (const auto& e : g.adj[u]) {
                int v = e.to;
                if (!in_mst[v] && e.weight < key[v]) {
                    res.parent[v] = u;
                    key[v] = e.weight;
                    edge_dist[v] = e.distance;
                    Q.decrease_key(node_ptr[v], e.weight);
                    if (record_trace) decreased.push_back(v);
                }
            }
        }

        if (record_trace) {
            step_idx++;
            TraceStep ts;
            ts.step = step_idx;
            ts.extracted_u = u;
            ts.parent_u = res.parent[u];
            ts.edge_weight = std::isinf(u_key) ? -1.0 : u_key;
            ts.decreased_neighbors = std::move(decreased);
            ts.heap_size = Q.size();
            ts.binomial_forest_json = Q.export_forest_json();
            res.trace.push_back(std::move(ts));
        }
    }

    res.elapsed_ms = timer.elapsed_ms();
    res.stats = Q.stats();
    compute_tree_metrics(res, n, r);
    return res;
}

// ============================================================================
// 2. DOI CHUNG 1: PRIM + INDEXED BINARY HEAP (Slide 2, 4, 39)
// ============================================================================
inline MSTResult prim_binary_heap(const DroneGraph& g) {
    HighResTimer timer;
    timer.start();

    const int n = g.num_vertices();
    const int r = g.root_id;
    const double INF = std::numeric_limits<double>::infinity();

    MSTResult res;
    res.algorithm = "prim_binary";
    res.num_edges = g.num_edges;
    res.parent.assign(n, -1);
    if (n == 0) return res;

    std::vector<double> key(n, INF);
    std::vector<double> edge_dist(n, 0.0);
    std::vector<bool> in_mst(n, false);

    BinaryHeap<int, true> Q(static_cast<size_t>(n));
    Q.reserve(static_cast<size_t>(n));

    key[r] = 0.0;
    for (int v = 0; v < n; ++v) {
        Q.insert(key[v], v);
    }

    while (!Q.empty()) {
        auto min_item = Q.extract_min();
        double u_key = min_item.first;
        int u = min_item.second;
        in_mst[u] = true;

        if (res.parent[u] != -1 && !std::isinf(u_key)) {
            res.mst_edges.push_back({res.parent[u], u, u_key, edge_dist[u]});
            res.total_weight += u_key;
            res.total_distance += edge_dist[u];
        }

        if (!std::isinf(u_key)) {
            for (const auto& e : g.adj[u]) {
                int v = e.to;
                if (!in_mst[v] && e.weight < key[v]) {
                    res.parent[v] = u;
                    key[v] = e.weight;
                    edge_dist[v] = e.distance;
                    Q.decrease_key_by_id(v, e.weight);
                }
            }
        }
    }

    res.elapsed_ms = timer.elapsed_ms();
    res.stats = Q.stats();
    compute_tree_metrics(res, n, r);
    return res;
}

// ============================================================================
// 3. DOI CHUNG 2: PRIM + FIBONACCI HEAP (Slide 2, 4, 39)
// ============================================================================
inline MSTResult prim_fibonacci_heap(const DroneGraph& g) {
    HighResTimer timer;
    timer.start();

    const int n = g.num_vertices();
    const int r = g.root_id;
    const double INF = std::numeric_limits<double>::infinity();

    MSTResult res;
    res.algorithm = "prim_fibonacci";
    res.num_edges = g.num_edges;
    res.parent.assign(n, -1);
    if (n == 0) return res;

    std::vector<double> key(n, INF);
    std::vector<double> edge_dist(n, 0.0);
    std::vector<bool> in_mst(n, false);
    std::vector<FibNode<int>*> node_ptr(n, nullptr);

    FibonacciHeap<int> Q;
    key[r] = 0.0;
    for (int v = 0; v < n; ++v) {
        node_ptr[v] = Q.insert(key[v], v);
    }

    while (!Q.empty()) {
        auto min_item = Q.extract_min();
        double u_key = min_item.first;
        int u = min_item.second;
        in_mst[u] = true;

        if (res.parent[u] != -1 && !std::isinf(u_key)) {
            res.mst_edges.push_back({res.parent[u], u, u_key, edge_dist[u]});
            res.total_weight += u_key;
            res.total_distance += edge_dist[u];
        }

        if (!std::isinf(u_key)) {
            for (const auto& e : g.adj[u]) {
                int v = e.to;
                if (!in_mst[v] && e.weight < key[v]) {
                    res.parent[v] = u;
                    key[v] = e.weight;
                    edge_dist[v] = e.distance;
                    Q.decrease_key(node_ptr[v], e.weight);
                }
            }
        }
    }

    res.elapsed_ms = timer.elapsed_ms();
    res.stats = Q.stats();
    compute_tree_metrics(res, n, r);
    return res;
}

// ============================================================================
// 4. MST-MERGEABLE-HEAP (Slides 37-38): KHAI THAC THAO TAC UNION O(lg n)
//    Ho tro ca Binomial Heap (O(lg n) UNION) va Binary Heap (Theta(n) UNION)
// ============================================================================
inline MSTResult mst_mergeable_binomial_heap(const DroneGraph& g) {
    HighResTimer timer;
    timer.start();

    const int n = g.num_vertices();
    MSTResult res;
    res.algorithm = "mst_mergeable_binomial";
    res.num_edges = g.num_edges;
    res.parent.assign(n, -1);
    if (n == 0) return res;

    DisjointSetUnion dsu(n);
    std::vector<BinomialHeap<BinomialEdgeData>> E(n);

    // Dong 2-6 Slide 38: khoi tao Vi = {vi}, Ei = Make-Binomial-Heap(), chen canh ke
    std::queue<int> active;
    for (int u = 0; u < n; ++u) {
        for (const auto& e : g.adj[u]) {
            E[u].insert(e.weight, {u, e.to, e.distance});
        }
        if (!E[u].empty()) {
            active.push(u);
        }
    }

    // Dong 7-14 Slide 38: While con hon 1 thanh phan -> Extract-Min & Binomial-Heap-Union
    while (dsu.components() > 1 && !active.empty()) {
        int cur = active.front();
        active.pop();
        int root_i = dsu.find(cur);
        if (root_i != cur) continue;  // da bi hop nhat truoc do

        while (!E[root_i].empty()) {
            auto item = E[root_i].extract_min();
            double w = item.first;
            const BinomialEdgeData& ed = item.second;
            int ru = dsu.find(ed.u);
            int rv = dsu.find(ed.v);
            if (ru != rv) {
                res.mst_edges.push_back({ed.u, ed.v, w, ed.distance});
                res.total_weight += w;
                res.total_distance += ed.distance;

                int new_root = -1, absorbed = -1;
                dsu.unite(ru, rv, &new_root, &absorbed);
                // Dong 14 Slide 38: Ei <- BINOMIAL-HEAP-UNION(Ei, Ej) - O(lg n)
                E[new_root].union_with(E[absorbed]);
                if (!E[new_root].empty()) {
                    active.push(new_root);
                }
                break;
            }
        }
    }

    res.elapsed_ms = timer.elapsed_ms();

    for (int i = 0; i < n; ++i) {
        res.stats.merge_from(E[i].stats());
    }
    // Dựng mang parent co goc tai g.root_id tu tap canh MST
    std::vector<std::vector<int>> tadj(n);
    for (const auto& e : res.mst_edges) {
        tadj[e.u].push_back(e.v);
        tadj[e.v].push_back(e.u);
    }
    std::vector<bool> vis(n, false);
    std::queue<int> bq;
    vis[g.root_id] = true;
    bq.push(g.root_id);
    while (!bq.empty()) {
        int u = bq.front();
        bq.pop();
        for (int v : tadj[u]) {
            if (!vis[v]) {
                vis[v] = true;
                res.parent[v] = u;
                bq.push(v);
            }
        }
    }
    compute_tree_metrics(res, n, g.root_id);
    return res;
}

inline MSTResult mst_mergeable_binary_heap(const DroneGraph& g) {
    HighResTimer timer;
    timer.start();

    const int n = g.num_vertices();
    MSTResult res;
    res.algorithm = "mst_mergeable_binary";
    res.num_edges = g.num_edges;
    res.parent.assign(n, -1);
    if (n == 0) return res;

    DisjointSetUnion dsu(n);
    std::vector<BinaryHeap<BinomialEdgeData, false>> E(n);

    std::queue<int> active;
    for (int u = 0; u < n; ++u) {
        for (const auto& e : g.adj[u]) {
            E[u].insert(e.weight, {u, e.to, e.distance});
        }
        if (!E[u].empty()) {
            active.push(u);
        }
    }

    while (dsu.components() > 1 && !active.empty()) {
        int cur = active.front();
        active.pop();
        int root_i = dsu.find(cur);
        if (root_i != cur) continue;

        while (!E[root_i].empty()) {
            auto item = E[root_i].extract_min();
            double w = item.first;
            const BinomialEdgeData& ed = item.second;
            int ru = dsu.find(ed.u);
            int rv = dsu.find(ed.v);
            if (ru != rv) {
                res.mst_edges.push_back({ed.u, ed.v, w, ed.distance});
                res.total_weight += w;
                res.total_distance += ed.distance;

                int new_root = -1, absorbed = -1;
                dsu.unite(ru, rv, &new_root, &absorbed);
                // Binary Heap UNION: Theta(n1 + n2) (Slide 2)
                E[new_root].union_with(E[absorbed]);
                if (!E[new_root].empty()) {
                    active.push(new_root);
                }
                break;
            }
        }
    }

    res.elapsed_ms = timer.elapsed_ms();
    for (int i = 0; i < n; ++i) {
        res.stats.merge_from(E[i].stats());
    }
    // Dung mang parent co goc tai g.root_id tu tap canh MST
    std::vector<std::vector<int>> tadj(n);
    for (const auto& e : res.mst_edges) {
        tadj[e.u].push_back(e.v);
        tadj[e.v].push_back(e.u);
    }
    std::vector<bool> vis(n, false);
    std::queue<int> bq;
    vis[g.root_id] = true;
    bq.push(g.root_id);
    while (!bq.empty()) {
        int u = bq.front();
        bq.pop();
        for (int v : tadj[u]) {
            if (!vis[v]) {
                vis[v] = true;
                res.parent[v] = u;
                bq.push(v);
            }
        }
    }
    compute_tree_metrics(res, n, g.root_id);
    return res;
}

// ============================================================================
// 5. KRUSKAL MST (Doi chung doc lap kiem thu tinh dung dan 100%)
// ============================================================================
inline MSTResult kruskal_mst(const DroneGraph& g) {
    HighResTimer timer;
    timer.start();

    const int n = g.num_vertices();
    MSTResult res;
    res.algorithm = "kruskal";
    res.num_edges = g.num_edges;
    res.parent.assign(n, -1);

    std::vector<UndirectedEdge> all_edges;
    all_edges.reserve(g.num_edges);
    for (int u = 0; u < n; ++u) {
        for (const auto& e : g.adj[u]) {
            if (u < e.to) {
                all_edges.push_back({u, e.to, e.weight, e.distance});
            }
        }
    }
    std::sort(all_edges.begin(), all_edges.end(),
              [](const UndirectedEdge& a, const UndirectedEdge& b) {
                  return a.weight < b.weight;
              });

    DisjointSetUnion dsu(n);
    for (const auto& e : all_edges) {
        if (dsu.unite(e.u, e.v)) {
            res.mst_edges.push_back(e);
            res.total_weight += e.weight;
            res.total_distance += e.distance;
            if (static_cast<int>(res.mst_edges.size()) == n - 1) break;
        }
    }

    res.elapsed_ms = timer.elapsed_ms();
    compute_tree_metrics(res, n, g.root_id);
    return res;
}

// ============================================================================
// 6. SANG TAO (PHAN IV): KHOI PHUC DONG KHI DRONE GAP SU CO (FAULT RECOVERY)
//    So sanh Khoi phuc cuc bo (Incremental Repair dung Binomial Heap) vs Chay lai Prim
// ============================================================================
struct FaultRecoveryResult {
    int total_drones = 0;
    int failed_count = 0;
    std::vector<int> failed_ids;
    int surviving_edges_kept = 0;
    int new_bridge_edges_added = 0;
    int detached_components = 0;
    double local_repair_ms = 0.0;
    double full_recompute_ms = 0.0;
    double local_repair_weight = 0.0;
    double full_recompute_weight = 0.0;
    int recovered_vertices = 0;
    std::vector<UndirectedEdge> repaired_edges;
    std::vector<UndirectedEdge> new_edges_only;
};

inline FaultRecoveryResult simulate_fault_recovery(const DroneGraph& g,
                                                   const MSTResult& base_mst,
                                                   const std::vector<int>& failed_ids) {
    const int n = g.num_vertices();
    FaultRecoveryResult fr;
    fr.total_drones = n;
    fr.failed_ids = failed_ids;
    fr.failed_count = static_cast<int>(failed_ids.size());

    std::vector<bool> is_failed(n, false);
    for (int id : failed_ids) {
        if (id >= 0 && id < n && id != g.root_id) {
            is_failed[id] = true;
        }
    }

    // --- Phuong phap A: Khoi phuc cuc bo bang Binomial Heap ---
    HighResTimer timer;
    timer.start();
    DisjointSetUnion dsu(n);
    std::vector<UndirectedEdge> surviving;
    surviving.reserve(base_mst.mst_edges.size());
    for (const auto& e : base_mst.mst_edges) {
        if (!is_failed[e.u] && !is_failed[e.v]) {
            surviving.push_back(e);
            dsu.unite(e.u, e.v);
        }
    }
    fr.surviving_edges_kept = static_cast<int>(surviving.size());

    // Dem so thanh phan song sot
    std::unordered_set<int> alive_comps;
    for (int i = 0; i < n; ++i) {
        if (!is_failed[i]) alive_comps.insert(dsu.find(i));
    }
    fr.detached_components = static_cast<int>(alive_comps.size());

    // Nap cac canh bien noi giua cac thanh phan bi tach vao Binomial Heap
    BinomialHeap<BinomialEdgeData> bridge_heap;
    for (int u = 0; u < n; ++u) {
        if (is_failed[u]) continue;
        int ru = dsu.find(u);
        for (const auto& e : g.adj[u]) {
            int v = e.to;
            if (u < v && !is_failed[v] && ru != dsu.find(v)) {
                bridge_heap.insert(e.weight, {u, v, e.distance});
            }
        }
    }

    double repaired_w = 0.0;
    for (const auto& e : surviving) repaired_w += e.weight;
    fr.repaired_edges = surviving;

    int merges_needed = fr.detached_components - 1;
    while (merges_needed > 0 && !bridge_heap.empty()) {
        auto item = bridge_heap.extract_min();
        const auto& ed = item.second;
        if (dsu.unite(ed.u, ed.v)) {
            UndirectedEdge ne{ed.u, ed.v, item.first, ed.distance};
            fr.repaired_edges.push_back(ne);
            fr.new_edges_only.push_back(ne);
            repaired_w += item.first;
            fr.new_bridge_edges_added++;
            merges_needed--;
        }
    }
    fr.local_repair_ms = timer.elapsed_ms();
    fr.local_repair_weight = repaired_w;

    // Dem so drone ket noi lai duoc voi root
    int root_comp = dsu.find(g.root_id);
    int rec = 0;
    for (int i = 0; i < n; ++i) {
        if (!is_failed[i] && dsu.find(i) == root_comp) rec++;
    }
    fr.recovered_vertices = rec;

    // --- Phuong phap B: Chay lai Prim + Binomial Heap toan phan tren do thi con song ---
    DroneGraph sub_g;
    sub_g.drones = g.drones;
    sub_g.root_id = g.root_id;
    sub_g.radio_range = g.radio_range;
    sub_g.weight_model = g.weight_model;
    sub_g.reset_edges();
    for (int u = 0; u < n; ++u) {
        if (is_failed[u]) continue;
        for (const auto& e : g.adj[u]) {
            if (u < e.to && !is_failed[e.to]) {
                sub_g.adj[u].push_back(e);
                sub_g.adj[e.to].push_back({u, e.weight, e.distance});
                sub_g.num_edges++;
            }
        }
    }
    MSTResult full_res = prim_binomial_heap<false>(sub_g, false);
    fr.full_recompute_ms = full_res.elapsed_ms;
    fr.full_recompute_weight = full_res.total_weight;

    return fr;
}

}  // namespace drone_mst
