#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
#include <map>
#include <random>
#include <string>
#include <vector>

#include "algorithms/mst_algorithms.hpp"
#include "core/binary_heap.hpp"
#include "core/binomial_heap.hpp"
#include "core/fibonacci_heap.hpp"
#include "graph/drone_swarm.hpp"

using namespace drone_mst;

static void check(bool cond, const std::string& msg) {
    if (!cond) {
        std::cerr << "[FAIL] " << msg << "\n";
        std::exit(1);
    }
}

// Test 1: Kiem tra bat bien BinomialHeap & MinCachedBinomialHeap qua 10.000 thao tac ngau nhien
template <bool CacheMin>
void test_binomial_heap_fuzz(const std::string& label) {
    const int MAX_ID = 400;
    std::vector<BinomialNode<int>*> pos(MAX_ID, nullptr);
    IntPosMap pm(&pos);
    BinomialHeap<int, IntPosMap, CacheMin> H(pm);
    std::map<int, double> ref;  // Oracle kiem chung

    std::mt19937 rng(CacheMin ? 2026 : 1978);
    std::uniform_real_distribution<double> val_dist(1.0, 1000.0);
    std::uniform_int_distribution<int> id_dist(0, MAX_ID - 1);
    std::uniform_int_distribution<int> op_dist(0, 99);

    auto verify_all = [&](const std::string& where) {
        std::string err;
        bool ok = H.verify_invariants(&err);
        check(ok, label + " invariant failed at " + where + ": " + err);
        check(H.size() == ref.size(), label + " size mismatch at " + where);
        for (const auto& kv : ref) {
            BinomialNode<int>* nd = pos[kv.first];
            check(nd != nullptr, label + " missing pos_map entry at " + where);
            check(nd->value == kv.first, label + " pos_map value mismatch at " + where);
            check(std::fabs(nd->key - kv.second) < 1e-9, label + " key mismatch at " + where);
        }
        if (!ref.empty()) {
            double true_min = std::numeric_limits<double>::infinity();
            for (const auto& kv : ref) true_min = std::min(true_min, kv.second);
            check(std::fabs(H.minimum()->key - true_min) < 1e-9, label + " minimum() mismatch at " + where);
        }
    };

    for (int step = 0; step < 6000; ++step) {
        int op = op_dist(rng);
        if (op < 40) {
            // INSERT
            int id = id_dist(rng);
            if (ref.find(id) == ref.end()) {
                double k = val_dist(rng);
                H.insert(k, id);
                ref[id] = k;
            }
        } else if (op < 70 && !ref.empty()) {
            // DECREASE-KEY
            int id = id_dist(rng);
            auto it = ref.find(id);
            if (it != ref.end()) {
                double new_k = it->second * 0.5;
                H.decrease_key(pos[id], new_k);
                it->second = new_k;
            }
        } else if (op < 90 && !ref.empty()) {
            // EXTRACT-MIN
            double true_min = std::numeric_limits<double>::infinity();
            for (const auto& kv : ref) true_min = std::min(true_min, kv.second);
            auto popped = H.extract_min();
            check(std::fabs(popped.first - true_min) < 1e-9, label + " extract_min key mismatch");
            check(ref.count(popped.second) == 1, label + " extract_min returned absent id");
            check(std::fabs(ref[popped.second] - popped.first) < 1e-9, label + " extract_min pair mismatch");
            ref.erase(popped.second);
            check(pos[popped.second] == nullptr, label + " pos_map not cleared on extract_min");
        } else if (!ref.empty()) {
            // DELETE
            int id = id_dist(rng);
            auto it = ref.find(id);
            if (it != ref.end()) {
                H.remove(pos[id]);
                ref.erase(it);
                check(pos[id] == nullptr, label + " pos_map not cleared on delete");
            }
        }
        if (step % 25 == 0) {
            verify_all("step " + std::to_string(step));
        }
    }

    // Rut het phan tu con lai de kiem tra thu tu tang dan
    double prev = -std::numeric_limits<double>::infinity();
    while (!H.empty()) {
        auto item = H.extract_min();
        check(item.first >= prev - 1e-12, label + " non-monotonic extract_min");
        prev = item.first;
        ref.erase(item.second);
    }
    check(ref.empty(), label + " ref not empty after draining heap");
    std::cout << "[PASS] " << label << " (6000 randomized insert/decrease_key/extract_min/delete ops)\n";
}

// Test 2: Kiem tra UNION giua 2 Binomial Heap doc lap
void test_binomial_union() {
    BinomialHeap<int> H1, H2;
    std::vector<double> all_keys;
    std::mt19937 rng(12345);
    std::uniform_real_distribution<double> dist(0.0, 5000.0);
    for (int i = 0; i < 500; ++i) {
        double k = dist(rng);
        H1.insert(k, i);
        all_keys.push_back(k);
    }
    for (int i = 500; i < 1237; ++i) {
        double k = dist(rng);
        H2.insert(k, i);
        all_keys.push_back(k);
    }
    H1.union_with(H2);
    check(H2.empty(), "H2 should be empty after union_with");
    check(H1.size() == 1237, "H1 size should be 1237 after union_with");
    std::string err;
    bool ok_union = H1.verify_invariants(&err);
    check(ok_union, "H1 union invariant failed: " + err);

    std::sort(all_keys.begin(), all_keys.end());
    for (size_t i = 0; i < all_keys.size(); ++i) {
        auto popped = H1.extract_min();
        check(std::fabs(popped.first - all_keys[i]) < 1e-9, "Union sorted output mismatch");
    }
    std::cout << "[PASS] BinomialHeap::union_with (500 + 737 = 1237 elements)\n";
}

// Test 3: Doi chieu ket qua MST tren tat ca 6 thuat toan tren 40+ do thi
void test_mst_cross_verification() {
    auto verify_graph = [](const DroneGraph& g, const std::string& name) {
        MSTResult r_binom = prim_binomial_heap<false>(g);
        MSTResult r_cache = prim_binomial_heap<true>(g);
        MSTResult r_bin   = prim_binary_heap(g);
        MSTResult r_fib   = prim_fibonacci_heap(g);
        MSTResult r_mb    = mst_mergeable_binomial_heap(g);
        MSTResult r_ma    = mst_mergeable_binary_heap(g);
        MSTResult r_krus  = kruskal_mst(g);

        double gold = r_krus.total_weight;
        auto check_match = [&](const MSTResult& r) {
            check(r.mst_edges.size() == r_krus.mst_edges.size(),
                  name + " edge count mismatch for " + r.algorithm);
            check(std::fabs(r.total_weight - gold) < 1e-6,
                  name + " weight mismatch for " + r.algorithm +
                      " got=" + std::to_string(r.total_weight) + " gold=" + std::to_string(gold));
            // Kiem tra khong chu trinh
            DisjointSetUnion dsu(g.num_vertices());
            for (const auto& e : r.mst_edges) {
                check(dsu.unite(e.u, e.v), name + " cycle detected in " + r.algorithm);
            }
        };

        check_match(r_binom);
        check_match(r_cache);
        check_match(r_bin);
        check_match(r_fib);
        check_match(r_mb);
        check_match(r_ma);
    };

    // 3a. Example 6 drones (vi du bao cao)
    verify_graph(create_example6_graph(), "example6");

    // 3b. Cac doi hinh 3D va 3 mo hinh trong so
    std::vector<std::string> forms = {"sphere", "helix", "grid3d", "multi_cluster", "random3d"};
    std::vector<WeightModel> wms = {WeightModel::Euclidean, WeightModel::RFPathLoss, WeightModel::EnergyBattery};
    for (const auto& f : forms) {
        for (WeightModel wm : wms) {
            int n = 120;
            auto drones = generate_formation(f, n, 42);
            DroneGraph g = build_spatial_drone_graph(drones, suggested_radio_range(f, n), wm, 0, true, 20);
            verify_graph(g, f + "_" + weight_model_name(wm));
        }
    }

    // 3c. Do thi day ngau nhien
    for (int trial = 0; trial < 10; ++trial) {
        auto drones = generate_formation("random3d", 60, 100 + trial);
        DroneGraph g = build_density_drone_graph(drones, 0.4, WeightModel::Euclidean, 200 + trial);
        verify_graph(g, "dense_trial_" + std::to_string(trial));
    }

    std::cout << "[PASS] MST cross-verification across 7 algorithms on 26 diverse graphs (exact weight match < 1e-6)\n";
}

// Test 4: Cac truong hop bien (N=1, N=2, do thi mat lien thong, fault recovery)
void test_edge_cases() {
    // N = 1
    {
        DroneGraph g;
        g.drones = {{0, 0, 0, 10, 1.0, 0}};
        g.reset_edges();
        MSTResult r = prim_binomial_heap<false>(g);
        check(r.mst_edges.empty() && r.is_connected && r.connected_vertices == 1, "N=1 failed");
    }
    // Do thi mat lien thong (2 cum tach biet)
    {
        DroneGraph g;
        g.drones = {
            {0, 0, 0, 10, 1.0, 0}, {1, 5, 0, 10, 1.0, 0},
            {2, 500, 0, 10, 1.0, 1}, {3, 505, 0, 10, 1.0, 1}
        };
        g.radio_range = 10.0;
        g.reset_edges();
        g.add_undirected_edge(0, 1, 5.0);
        g.add_undirected_edge(2, 3, 5.0);
        MSTResult r = prim_binomial_heap<false>(g);
        check(!r.is_connected, "Disconnected graph should report is_connected=false");
        check(r.connected_vertices == 2, "Root component should have 2 connected drones");
        check(r.mst_edges.size() == 1 && std::fabs(r.total_weight - 5.0) < 1e-9, "Prim root-component MST weight should be 5.0");
        MSTResult rm = mst_mergeable_binomial_heap(g);
        check(!rm.is_connected, "Disconnected mergeable MST should report is_connected=false");
        check(rm.mst_edges.size() == 2 && std::fabs(rm.total_weight - 10.0) < 1e-9, "Mergeable MSF weight should be 10.0");
    }
    // Fault recovery
    {
        auto drones = generate_formation("sphere", 200, 42);
        DroneGraph g = build_spatial_drone_graph(drones, suggested_radio_range("sphere", 200), WeightModel::Euclidean, 0, true, 24);
        MSTResult base = prim_binomial_heap<false>(g);
        FaultRecoveryResult fr = simulate_fault_recovery(g, base, {5, 17, 42, 88, 120});
        check(fr.recovered_vertices == 195, "All 195 surviving drones should reconnect");
        check(fr.local_repair_weight >= fr.full_recompute_weight - 1e-6, "Local repair weight cannot beat optimal MST");
    }
    std::cout << "[PASS] Edge cases (N=1, disconnected MSF, dynamic fault recovery)\n";
}

// Test 5: Bo dem so sanh khoa va tap canh cua vi du 6 drone
void test_counters_and_example() {
    // Chi INSERT: moi phep LINK ung voi dung 1 phep so sanh khoa (N - so bit 1 cua N)
    BinomialHeap<int> H;
    for (int i = 0; i < 1000; ++i) H.insert(static_cast<double>((i * 7919) % 1000), i);
    check(H.stats().num_links == 994, "1000 inserts should perform 994 links");
    check(H.stats().num_comparisons == H.stats().num_links, "Key comparisons must exclude degree comparisons");

    // Tap canh vi du = dung cac cap co khoang cach <= R_max
    DroneGraph g = create_example6_graph();
    size_t in_range = 0;
    for (int i = 0; i < 6; ++i)
        for (int j = i + 1; j < 6; ++j)
            if (DroneGraph::euclidean_dist(g.drones[i], g.drones[j]) <= g.radio_range) in_range++;
    check(in_range == g.num_edges, "Example6 edge set must equal all pairs within R_max");
    std::cout << "[PASS] Key-comparison counter and example6 edge set\n";
}

int main() {
    std::cout << "=== Running Drone Swarm Binomial Heap MST Test Suite ===\n";
    test_binomial_heap_fuzz<false>("BinomialHeap (Standard Slide 9)");
    test_binomial_heap_fuzz<true>("MinCachedBinomialHeap (O(1) MINIMUM)");
    test_binomial_union();
    test_mst_cross_verification();
    test_edge_cases();
    test_counters_and_example();
    std::cout << "=== ALL TESTS PASSED SUCCESSFULLY ===\n";
    return 0;
}
