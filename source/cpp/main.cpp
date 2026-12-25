#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "algorithms/mst_algorithms.hpp"
#include "core/binary_heap.hpp"
#include "core/binomial_heap.hpp"
#include "core/timer.hpp"
#include "graph/drone_swarm.hpp"

using namespace drone_mst;

namespace {

std::string get_arg(const std::unordered_map<std::string, std::string>& args,
                    const std::string& key,
                    const std::string& def_val) {
    auto it = args.find(key);
    return (it != args.end()) ? it->second : def_val;
}

double mean_of(const std::vector<double>& v) {
    if (v.empty()) return 0.0;
    double s = std::accumulate(v.begin(), v.end(), 0.0);
    return s / static_cast<double>(v.size());
}

double std_of(const std::vector<double>& v, double m) {
    if (v.size() <= 1) return 0.0;
    double sq = 0.0;
    for (double x : v) {
        double d = x - m;
        sq += d * d;
    }
    return std::sqrt(sq / static_cast<double>(v.size() - 1));
}

double median_of(std::vector<double> v) {
    if (v.empty()) return 0.0;
    std::sort(v.begin(), v.end());
    size_t mid = v.size() / 2;
    if (v.size() % 2 == 0) return 0.5 * (v[mid - 1] + v[mid]);
    return v[mid];
}

void print_demo_json(const DroneGraph& g, const MSTResult& res, std::ostream& os) {
    os << std::fixed << std::setprecision(4);
    os << "{\n";
    os << "  \"algorithm\": \"" << res.algorithm << "\",\n";
    os << "  \"num_vertices\": " << res.num_vertices << ",\n";
    os << "  \"num_edges\": " << res.num_edges << ",\n";
    os << "  \"root_id\": " << res.root_id << ",\n";
    os << "  \"radio_range\": " << g.radio_range << ",\n";
    os << "  \"weight_model\": \"" << weight_model_name(g.weight_model) << "\",\n";
    os << "  \"total_weight\": " << res.total_weight << ",\n";
    os << "  \"total_distance\": " << res.total_distance << ",\n";
    os << "  \"max_hop_depth\": " << res.max_hop_depth << ",\n";
    os << "  \"max_degree\": " << res.max_degree << ",\n";
    os << "  \"connected_vertices\": " << res.connected_vertices << ",\n";
    os << "  \"is_connected\": " << (res.is_connected ? "true" : "false") << ",\n";
    os << "  \"elapsed_ms\": " << res.elapsed_ms << ",\n";
    os << "  \"stats\": {"
       << "\"inserts\":" << res.stats.num_inserts
       << ",\"extract_mins\":" << res.stats.num_extract_mins
       << ",\"decrease_keys\":" << res.stats.num_decrease_keys
       << ",\"unions\":" << res.stats.num_unions
       << ",\"links\":" << res.stats.num_links
       << ",\"key_swaps\":" << res.stats.num_key_swaps
       << ",\"comparisons\":" << res.stats.num_comparisons
       << ",\"max_root_list_len\":" << res.stats.max_root_list_len
       << "},\n";

    os << "  \"drones\": [";
    for (size_t i = 0; i < g.drones.size(); ++i) {
        const auto& d = g.drones[i];
        if (i > 0) os << ",";
        os << "{\"id\":" << d.id
           << ",\"x\":" << d.x
           << ",\"y\":" << d.y
           << ",\"z\":" << d.z
           << ",\"battery\":" << d.battery
           << ",\"cluster\":" << d.cluster_id << "}";
    }
    os << "],\n";

    os << "  \"mst_edges\": [";
    for (size_t i = 0; i < res.mst_edges.size(); ++i) {
        const auto& e = res.mst_edges[i];
        if (i > 0) os << ",";
        os << "{\"u\":" << e.u
           << ",\"v\":" << e.v
           << ",\"w\":" << e.weight
           << ",\"d\":" << e.distance << "}";
    }
    os << "]";

    if (!res.trace.empty()) {
        os << ",\n  \"graph_edges\": [";
        bool first_ge = true;
        for (int u = 0; u < g.num_vertices(); ++u) {
            for (const auto& e : g.adj[u]) {
                if (u < e.to) {
                    if (!first_ge) os << ",";
                    first_ge = false;
                    os << "{\"u\":" << u << ",\"v\":" << e.to
                       << ",\"w\":" << e.weight << ",\"d\":" << e.distance << "}";
                }
            }
        }
        os << "],\n  \"trace\": [\n";
        for (size_t i = 0; i < res.trace.size(); ++i) {
            const auto& ts = res.trace[i];
            if (i > 0) os << ",\n";
            os << "    {\"step\":" << ts.step
               << ",\"extracted_u\":" << ts.extracted_u
               << ",\"parent_u\":" << ts.parent_u
               << ",\"edge_weight\":" << ts.edge_weight
               << ",\"heap_size\":" << ts.heap_size
               << ",\"decreased\":[";
            for (size_t j = 0; j < ts.decreased_neighbors.size(); ++j) {
                if (j > 0) os << ",";
                os << ts.decreased_neighbors[j];
            }
            os << "],\"forest\":" << ts.binomial_forest_json << "}";
        }
        os << "\n  ]\n";
    } else {
        os << "\n";
    }
    os << "}\n";
}

// Thi nghiem 4D: do ben vung cua mo hinh trong so pin tren 5 doi hinh, 3 muc beta, 20 hat giong (N = 1000)
// Khong do thoi gian nen ket qua lap lai duoc hoan toan.
void run_battery_formations(const std::string& out_dir) {
    std::ofstream f(out_dir + "/exp4d_battery_formations.csv");
    f << "formation,beta,seeds,low_batt_avg,relay_euclid_avg,relay_energy_avg,relay_change_pct,"
      << "length_change_pct,depth_change_pct,depth_change_min_pct,depth_change_max_pct\n";
    const int n = 1000;
    const int seeds = 20;
    for (const std::string& form : std::vector<std::string>{"sphere", "grid3d", "multi_cluster", "helix", "random3d"}) {
        const double R = suggested_radio_range(form, n);
        for (double beta : std::vector<double>{0.3, 0.6, 0.9}) {
            double low = 0, relay_e = 0, relay_b = 0;
            std::vector<double> len_pct, depth_pct;
            for (int s = 0; s < seeds; ++s) {
                auto drones = generate_formation(form, n, 7000 + static_cast<uint32_t>(s));
                MSTResult r[2];
                for (int m = 0; m < 2; ++m) {
                    DroneGraph g = build_spatial_drone_graph(
                        drones, R, m == 0 ? WeightModel::Euclidean : WeightModel::EnergyBattery, 0, true, 24, beta);
                    r[m] = prim_binomial_heap<false>(g);
                    std::vector<int> deg(n, 0);
                    for (const auto& e : r[m].mst_edges) {
                        deg[e.u]++;
                        deg[e.v]++;
                    }
                    for (int i = 0; i < n; ++i) {
                        if (drones[i].battery >= 0.35) continue;
                        if (m == 0) low += 1;
                        if (deg[i] >= 2) (m == 0 ? relay_e : relay_b) += 1;
                    }
                }
                len_pct.push_back((r[1].total_distance / r[0].total_distance - 1.0) * 100.0);
                depth_pct.push_back((static_cast<double>(r[1].max_hop_depth) / r[0].max_hop_depth - 1.0) * 100.0);
            }
            f << form << "," << std::fixed << std::setprecision(1) << beta << "," << seeds << ","
              << std::setprecision(2) << low / seeds << "," << relay_e / seeds << "," << relay_b / seeds << ","
              << (relay_b / relay_e - 1.0) * 100.0 << "," << mean_of(len_pct) << "," << mean_of(depth_pct) << ","
              << *std::min_element(depth_pct.begin(), depth_pct.end()) << ","
              << *std::max_element(depth_pct.begin(), depth_pct.end()) << "\n";
        }
    }
}

// Chay toan bo 4 nhom thi nghiem va xuat CSV vao thu muc out_dir
void run_full_benchmarks(const std::string& out_dir) {
    std::cerr << "[Benchmark] Running Experiment 1: Sparse 3D Drone Swarm Scaling (N = 100..10000)...\n";
    {
        std::ofstream f(out_dir + "/exp1_sparse_scaling.csv");
        f << "formation,N,E,algorithm,trials,mean_ms,std_ms,median_ms,min_ms,max_ms,"
          << "total_weight,inserts,extract_mins,decrease_keys,unions,links,key_swaps,comparisons,max_root_len,est_heap_bytes\n";

        std::vector<int> sizes = {100, 250, 500, 1000, 2000, 3500, 5000, 7500, 10000};
        std::vector<std::string> algos = {"prim_binomial", "prim_binomial_cached", "prim_binary", "prim_fibonacci"};

        for (int n : sizes) {
            int trials = (n <= 5000) ? 15 : 8;
            double R = suggested_radio_range("sphere", n);
            auto drones = generate_formation("sphere", n, 42 + static_cast<uint32_t>(n));
            DroneGraph g = build_spatial_drone_graph(drones, R, WeightModel::Euclidean, 0, true, 24);

            for (const auto& algo : algos) {
                // Warm-up 2 runs
                for (int w = 0; w < 2; ++w) {
                    if (algo == "prim_binomial") prim_binomial_heap<false>(g);
                    else if (algo == "prim_binomial_cached") prim_binomial_heap<true>(g);
                    else if (algo == "prim_binary") prim_binary_heap(g);
                    else prim_fibonacci_heap(g);
                }

                std::vector<double> times;
                times.reserve(trials);
                MSTResult last_res;
                for (int t = 0; t < trials; ++t) {
                    if (algo == "prim_binomial") last_res = prim_binomial_heap<false>(g);
                    else if (algo == "prim_binomial_cached") last_res = prim_binomial_heap<true>(g);
                    else if (algo == "prim_binary") last_res = prim_binary_heap(g);
                    else last_res = prim_fibonacci_heap(g);
                    times.push_back(last_res.elapsed_ms);
                }

                double m = mean_of(times);
                double s = std_of(times, m);
                double med = median_of(times);
                double mn = *std::min_element(times.begin(), times.end());
                double mx = *std::max_element(times.begin(), times.end());

                size_t node_bytes = 0;
                if (algo == "prim_binomial" || algo == "prim_binomial_cached") {
                    node_bytes = sizeof(BinomialNode<int>) + sizeof(BinomialNode<int>*);
                } else if (algo == "prim_binary") {
                    node_bytes = sizeof(BinaryHeap<int, true>::Entry) + sizeof(int);
                } else {
                    node_bytes = sizeof(FibNode<int>) + sizeof(FibNode<int>*);
                }

                f << "sphere," << n << "," << g.num_edges << "," << algo << "," << trials << ","
                  << std::fixed << std::setprecision(5)
                  << m << "," << s << "," << med << "," << mn << "," << mx << ","
                  << std::setprecision(4) << last_res.total_weight << ","
                  << last_res.stats.num_inserts << ","
                  << last_res.stats.num_extract_mins << ","
                  << last_res.stats.num_decrease_keys << ","
                  << last_res.stats.num_unions << ","
                  << last_res.stats.num_links << ","
                  << last_res.stats.num_key_swaps << ","
                  << last_res.stats.num_comparisons << ","
                  << last_res.stats.max_root_list_len << ","
                  << (static_cast<size_t>(n) * node_bytes) << "\n";
            }
            std::cerr << "  Done N=" << n << " (|E|=" << g.num_edges << ")\n";
        }
    }

    std::cerr << "[Benchmark] Running Experiment 2: Density Impact (Sparse -> Dense, Slide 4)...\n";
    {
        std::ofstream f(out_dir + "/exp2_density_impact.csv");
        f << "N,density,E,algorithm,trials,mean_ms,std_ms,decrease_keys,comparisons\n";

        int n = 1000;
        std::vector<double> densities = {0.02, 0.05, 0.15, 0.30, 0.50, 0.80};
        std::vector<std::string> algos = {"prim_binomial", "prim_binary", "prim_fibonacci"};
        auto drones = generate_formation("random3d", n, 777);

        for (double dens : densities) {
            DroneGraph g = build_density_drone_graph(drones, dens, WeightModel::Euclidean, 1000 + static_cast<uint32_t>(dens * 1000));
            int trials = 10;
            for (const auto& algo : algos) {
                // Warm-up
                if (algo == "prim_binomial") prim_binomial_heap<false>(g);
                else if (algo == "prim_binary") prim_binary_heap(g);
                else prim_fibonacci_heap(g);

                std::vector<double> times;
                MSTResult last_res;
                for (int t = 0; t < trials; ++t) {
                    if (algo == "prim_binomial") last_res = prim_binomial_heap<false>(g);
                    else if (algo == "prim_binary") last_res = prim_binary_heap(g);
                    else last_res = prim_fibonacci_heap(g);
                    times.push_back(last_res.elapsed_ms);
                }
                double m = mean_of(times);
                double s = std_of(times, m);
                f << n << "," << std::fixed << std::setprecision(2) << dens << ","
                  << g.num_edges << "," << algo << "," << trials << ","
                  << std::setprecision(5) << m << "," << s << ","
                  << last_res.stats.num_decrease_keys << ","
                  << last_res.stats.num_comparisons << "\n";
            }
            std::cerr << "  Done density=" << dens << " (|E|=" << g.num_edges << ")\n";
        }
    }

    std::cerr << "[Benchmark] Running Experiment 3A: UNION Micro-Benchmark (Binomial O(lg n) vs Binary Theta(n))...\n";
    {
        std::ofstream f(out_dir + "/exp3a_union_micro.csv");
        f << "total_elements,num_clusters,cluster_size,heap_type,trials,mean_ms,std_ms,unions,links,comparisons\n";

        std::vector<int> total_sizes = {1000, 2000, 5000, 10000, 20000, 40000};
        const int cluster_size = 50;
        const int trials = 10;

        for (int total_n : total_sizes) {
            int num_clusters = total_n / cluster_size;
            std::mt19937 rng(2026 + static_cast<uint32_t>(total_n));
            std::uniform_real_distribution<double> kd(1.0, 1000.0);
            std::vector<double> keys(total_n);
            for (int i = 0; i < total_n; ++i) keys[i] = kd(rng);

            // Binomial Heap UNION (1 warm-up + trials)
            {
                std::vector<double> times;
                HeapStats last_stats;
                for (int t = -1; t < trials; ++t) {
                    std::vector<BinomialHeap<int>> heaps(num_clusters);
                    for (int c = 0; c < num_clusters; ++c) {
                        for (int j = 0; j < cluster_size; ++j) {
                            int idx = c * cluster_size + j;
                            heaps[c].insert(keys[idx], idx);
                        }
                    }
                    heaps[0].mutable_stats().reset();
                    HighResTimer timer;
                    timer.start();
                    for (int c = 1; c < num_clusters; ++c) {
                        heaps[0].union_with(heaps[c]);
                    }
                    double el = timer.elapsed_ms();
                    if (t >= 0) {
                        times.push_back(el);
                        last_stats = heaps[0].stats();
                    }
                }
                double m = mean_of(times);
                f << total_n << "," << num_clusters << "," << cluster_size << ",binomial," << trials << ","
                  << std::fixed << std::setprecision(5) << m << "," << std_of(times, m) << ","
                  << last_stats.num_unions << "," << last_stats.num_links << "," << last_stats.num_comparisons << "\n";
            }

            // Binary Heap UNION (1 warm-up + trials)
            {
                std::vector<double> times;
                HeapStats last_stats;
                for (int t = -1; t < trials; ++t) {
                    std::vector<BinaryHeap<int, false>> heaps(num_clusters);
                    for (int c = 0; c < num_clusters; ++c) {
                        for (int j = 0; j < cluster_size; ++j) {
                            int idx = c * cluster_size + j;
                            heaps[c].insert(keys[idx], idx);
                        }
                    }
                    heaps[0].mutable_stats().reset();
                    HighResTimer timer;
                    timer.start();
                    for (int c = 1; c < num_clusters; ++c) {
                        heaps[0].union_with(heaps[c]);
                    }
                    double el = timer.elapsed_ms();
                    if (t >= 0) {
                        times.push_back(el);
                        last_stats = heaps[0].stats();
                    }
                }
                double m = mean_of(times);
                f << total_n << "," << num_clusters << "," << cluster_size << ",binary," << trials << ","
                  << std::fixed << std::setprecision(5) << m << "," << std_of(times, m) << ","
                  << last_stats.num_unions << "," << last_stats.num_links << "," << last_stats.num_comparisons << "\n";
            }
        }
    }

    std::cerr << "[Benchmark] Running Experiment 3B: MST-Mergeable-Heap (Slide 38) Binomial vs Binary...\n";
    {
        std::ofstream f(out_dir + "/exp3b_mst_mergeable.csv");
        f << "N,E,algorithm,trials,mean_ms,std_ms,unions,links,comparisons,total_weight\n";

        std::vector<int> sizes = {200, 500, 1000, 1500, 2500, 4000};
        for (int n : sizes) {
            int trials = (n <= 1500) ? 10 : 5;
            double R = suggested_radio_range("multi_cluster", n);
            auto drones = generate_formation("multi_cluster", n, 303 + static_cast<uint32_t>(n), 6);
            DroneGraph g = build_spatial_drone_graph(drones, R, WeightModel::Euclidean, 0, true, 20);

            for (const std::string& algo : std::vector<std::string>{"mst_mergeable_binomial", "mst_mergeable_binary"}) {
                std::vector<double> times;
                MSTResult last_res;
                for (int t = 0; t < trials; ++t) {
                    if (algo == "mst_mergeable_binomial") last_res = mst_mergeable_binomial_heap(g);
                    else last_res = mst_mergeable_binary_heap(g);
                    times.push_back(last_res.elapsed_ms);
                }
                double m = mean_of(times);
                f << n << "," << g.num_edges << "," << algo << "," << trials << ","
                  << std::fixed << std::setprecision(5) << m << "," << std_of(times, m) << ","
                  << last_res.stats.num_unions << "," << last_res.stats.num_links << ","
                  << last_res.stats.num_comparisons << "," << std::setprecision(4) << last_res.total_weight << "\n";
            }
            std::cerr << "  Done Mergeable-MST N=" << n << " (|E|=" << g.num_edges << ")\n";
        }
    }

    std::cerr << "[Benchmark] Running Experiment 4A: Binomial Heap Internal Properties & Amortized INSERT...\n";
    {
        std::ofstream f(out_dir + "/exp4a_binomial_properties.csv");
        f << "N,theory_max_trees,observed_max_trees,total_links_on_n_inserts,avg_links_per_insert,avg_union_steps_per_insert\n";
        std::vector<int> sizes = {64, 127, 255, 500, 1000, 2047, 4095, 5000, 8191, 10000};
        for (int n : sizes) {
            BinomialHeap<int> H;
            std::mt19937 rng(99 + static_cast<uint32_t>(n));
            std::uniform_real_distribution<double> kd(1.0, 10000.0);
            for (int i = 0; i < n; ++i) {
                H.insert(kd(rng), i);
            }
            int theory_max = static_cast<int>(std::floor(std::log2(static_cast<double>(n)))) + 1;
            double avg_links = static_cast<double>(H.stats().num_links) / static_cast<double>(n);
            f << n << "," << theory_max << "," << H.stats().max_root_list_len << ","
              << H.stats().num_links << "," << std::fixed << std::setprecision(5) << avg_links << ","
              << static_cast<double>(H.stats().num_union_steps) / static_cast<double>(n) << "\n";
        }
    }

    std::cerr << "[Benchmark] Running Experiment 4B: Energy-Battery Model & Dynamic Fault Recovery...\n";
    {
        // 4B-1: So sanh trong so Euclidean vs Energy-Battery tren dan 2000 drone
        std::ofstream fb(out_dir + "/exp4b_battery_awareness.csv");
        fb << "N,weight_model,total_distance,max_hop_depth,max_degree,low_batt_avg_degree,low_batt_max_degree,low_batt_relay_count\n";
        for (int n : std::vector<int>{500, 1000, 2000, 5000}) {
            double R = suggested_radio_range("sphere", n);
            auto drones = generate_formation("sphere", n, 555 + static_cast<uint32_t>(n));
            for (WeightModel wm : std::vector<WeightModel>{WeightModel::Euclidean, WeightModel::RFPathLoss, WeightModel::EnergyBattery}) {
                DroneGraph g = build_spatial_drone_graph(drones, R, wm, 0, true, 24);
                MSTResult r = prim_binomial_heap<false>(g);
                std::vector<int> deg(n, 0);
                for (const auto& e : r.mst_edges) {
                    deg[e.u]++;
                    deg[e.v]++;
                }
                int low_cnt = 0, low_deg_sum = 0, low_deg_max = 0, low_relay = 0;
                for (int i = 0; i < n; ++i) {
                    if (drones[i].battery < 0.35) {
                        low_cnt++;
                        low_deg_sum += deg[i];
                        if (deg[i] > low_deg_max) low_deg_max = deg[i];
                        if (deg[i] >= 2) low_relay++;
                    }
                }
                double low_avg = (low_cnt > 0) ? static_cast<double>(low_deg_sum) / low_cnt : 0.0;
                fb << n << "," << weight_model_name(wm) << ","
                   << std::fixed << std::setprecision(3) << r.total_distance << ","
                   << r.max_hop_depth << "," << r.max_degree << ","
                   << std::setprecision(4) << low_avg << "," << low_deg_max << "," << low_relay << "\n";
            }
        }

        // 4B-2: Khoi phuc su co dong (Fault Recovery)
        std::ofstream ff(out_dir + "/exp4c_fault_recovery.csv");
        ff << "N,fail_pct,failed_count,detached_components,new_bridges,local_repair_ms,full_recompute_ms,speedup,weight_gap_pct\n";
        for (int n : std::vector<int>{1000, 2000, 5000}) {
            double R = suggested_radio_range("sphere", n);
            auto drones = generate_formation("sphere", n, 808 + static_cast<uint32_t>(n));
            DroneGraph g = build_spatial_drone_graph(drones, R, WeightModel::Euclidean, 0, true, 24);
            MSTResult base_mst = prim_binomial_heap<false>(g);

            for (double pct : std::vector<double>{0.005, 0.01, 0.02, 0.05}) {
                int fcnt = std::max(1, static_cast<int>(std::round(n * pct)));
                std::mt19937 rng(9000 + n + fcnt);
                std::vector<int> pool(n - 1);
                std::iota(pool.begin(), pool.end(), 1);
                std::shuffle(pool.begin(), pool.end(), rng);
                std::vector<int> failed(pool.begin(), pool.begin() + fcnt);

                // Lap 10 lan lay trung binh
                double sum_loc = 0.0, sum_full = 0.0;
                FaultRecoveryResult last_fr;
                for (int t = 0; t < 10; ++t) {
                    last_fr = simulate_fault_recovery(g, base_mst, failed);
                    sum_loc += last_fr.local_repair_ms;
                    sum_full += last_fr.full_recompute_ms;
                }
                double m_loc = sum_loc / 10.0;
                double m_full = sum_full / 10.0;
                double speedup = (m_loc > 1e-9) ? (m_full / m_loc) : 0.0;
                double gap_pct = (last_fr.full_recompute_weight > 1e-9)
                                     ? ((last_fr.local_repair_weight - last_fr.full_recompute_weight) /
                                        last_fr.full_recompute_weight * 100.0)
                                     : 0.0;
                ff << n << "," << std::fixed << std::setprecision(3) << (pct * 100.0) << ","
                   << fcnt << "," << last_fr.detached_components << ","
                   << last_fr.new_bridge_edges_added << ","
                   << std::setprecision(5) << m_loc << "," << m_full << ","
                   << std::setprecision(3) << speedup << "," << gap_pct << "\n";
            }
        }
    }
    std::cerr << "[Benchmark] Running Experiment 4D: Battery Model across 5 Formations...\n";
    run_battery_formations(out_dir);
    std::cerr << "[Benchmark] All experiments completed! CSVs saved to: " << out_dir << "\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::unordered_map<std::string, std::string> args;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if (a.rfind("--", 0) == 0 && i + 1 < argc) {
            args[a.substr(2)] = argv[++i];
        } else if (a.rfind("--", 0) == 0) {
            args[a.substr(2)] = "true";
        }
    }

    std::string mode = get_arg(args, "mode", "demo");

    if (mode == "benchmark") {
        std::string out_dir = get_arg(args, "out", "results");
        run_full_benchmarks(out_dir);
        return 0;
    }

    if (mode == "battery") {
        run_battery_formations(get_arg(args, "out", "results"));
        return 0;
    }

    if (mode == "example6" || mode == "trace") {
        DroneGraph g;
        if (mode == "example6" || get_arg(args, "formation", "example6") == "example6") {
            g = create_example6_graph();
        } else {
            int n = std::stoi(get_arg(args, "n", "12"));
            n = std::min(std::max(n, 3), 30);
            std::string formation = get_arg(args, "formation", "sphere");
            uint32_t seed = static_cast<uint32_t>(std::stoul(get_arg(args, "seed", "42")));
            double R = std::stod(get_arg(args, "range", std::to_string(suggested_radio_range(formation, n))));
            WeightModel wm = parse_weight_model(get_arg(args, "weight", "euclidean"));
            auto drones = generate_formation(formation, n, seed);
            g = build_spatial_drone_graph(drones, R, wm, 0, true, 16);
        }
        MSTResult res = prim_binomial_heap<false>(g, true);
        print_demo_json(g, res, std::cout);
        return 0;
    }

    if (mode == "merge") {
        int n = std::stoi(get_arg(args, "n", "1000"));
        int clusters = std::stoi(get_arg(args, "clusters", "6"));
        uint32_t seed = static_cast<uint32_t>(std::stoul(get_arg(args, "seed", "42")));
        double R = std::stod(get_arg(args, "range", std::to_string(suggested_radio_range("multi_cluster", n))));
        WeightModel wm = parse_weight_model(get_arg(args, "weight", "euclidean"));
        auto drones = generate_formation("multi_cluster", n, seed, clusters);
        DroneGraph g = build_spatial_drone_graph(drones, R, wm, 0, true, 20);

        MSTResult r_bin = mst_mergeable_binomial_heap(g);
        MSTResult r_ary = mst_mergeable_binary_heap(g);

        std::cout << std::fixed << std::setprecision(4);
        std::cout << "{\n";
        std::cout << "  \"num_vertices\": " << n << ",\n";
        std::cout << "  \"num_edges\": " << g.num_edges << ",\n";
        std::cout << "  \"num_clusters\": " << clusters << ",\n";
        std::cout << "  \"binomial_ms\": " << r_bin.elapsed_ms << ",\n";
        std::cout << "  \"binary_ms\": " << r_ary.elapsed_ms << ",\n";
        std::cout << "  \"speedup\": " << (r_bin.elapsed_ms > 1e-9 ? r_ary.elapsed_ms / r_bin.elapsed_ms : 1.0) << ",\n";
        std::cout << "  \"binomial_unions\": " << r_bin.stats.num_unions << ",\n";
        std::cout << "  \"binomial_links\": " << r_bin.stats.num_links << ",\n";
        std::cout << "  \"binary_comparisons\": " << r_ary.stats.num_comparisons << ",\n";
        std::cout << "  \"binomial_comparisons\": " << r_bin.stats.num_comparisons << ",\n";
        std::cout << "  \"total_weight\": " << r_bin.total_weight << ",\n";
        std::cout << "  \"drones\": [";
        for (size_t i = 0; i < g.drones.size(); ++i) {
            const auto& d = g.drones[i];
            if (i > 0) std::cout << ",";
            std::cout << "{\"id\":" << d.id << ",\"x\":" << d.x << ",\"y\":" << d.y
                      << ",\"z\":" << d.z << ",\"battery\":" << d.battery
                      << ",\"cluster\":" << d.cluster_id << "}";
        }
        std::cout << "],\n  \"mst_edges\": [";
        for (size_t i = 0; i < r_bin.mst_edges.size(); ++i) {
            const auto& e = r_bin.mst_edges[i];
            if (i > 0) std::cout << ",";
            std::cout << "{\"u\":" << e.u << ",\"v\":" << e.v
                      << ",\"w\":" << e.weight << ",\"d\":" << e.distance << "}";
        }
        std::cout << "]\n}\n";
        return 0;
    }

    if (mode == "fault") {
        int n = std::stoi(get_arg(args, "n", "500"));
        double fail_pct = std::stod(get_arg(args, "fail_pct", "0.03"));
        std::string formation = get_arg(args, "formation", "sphere");
        uint32_t seed = static_cast<uint32_t>(std::stoul(get_arg(args, "seed", "42")));
        double R = std::stod(get_arg(args, "range", std::to_string(suggested_radio_range(formation, n))));
        auto drones = generate_formation(formation, n, seed);
        DroneGraph g = build_spatial_drone_graph(drones, R, WeightModel::Euclidean, 0, true, 24);
        MSTResult base = prim_binomial_heap<false>(g);

        int fcnt = std::max(1, static_cast<int>(std::round(n * fail_pct)));
        std::mt19937 rng(seed + 999);
        std::vector<int> pool(n - 1);
        std::iota(pool.begin(), pool.end(), 1);
        std::shuffle(pool.begin(), pool.end(), rng);
        std::vector<int> failed(pool.begin(), pool.begin() + std::min(fcnt, n - 1));

        FaultRecoveryResult fr = simulate_fault_recovery(g, base, failed);
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "{\n";
        std::cout << "  \"total_drones\": " << fr.total_drones << ",\n";
        std::cout << "  \"failed_count\": " << fr.failed_count << ",\n";
        std::cout << "  \"detached_components\": " << fr.detached_components << ",\n";
        std::cout << "  \"surviving_edges_kept\": " << fr.surviving_edges_kept << ",\n";
        std::cout << "  \"new_bridge_edges_added\": " << fr.new_bridge_edges_added << ",\n";
        std::cout << "  \"local_repair_ms\": " << fr.local_repair_ms << ",\n";
        std::cout << "  \"full_recompute_ms\": " << fr.full_recompute_ms << ",\n";
        std::cout << "  \"local_repair_weight\": " << fr.local_repair_weight << ",\n";
        std::cout << "  \"full_recompute_weight\": " << fr.full_recompute_weight << ",\n";
        std::cout << "  \"recovered_vertices\": " << fr.recovered_vertices << ",\n";
        std::cout << "  \"failed_ids\": [";
        for (size_t i = 0; i < fr.failed_ids.size(); ++i) {
            if (i > 0) std::cout << ",";
            std::cout << fr.failed_ids[i];
        }
        std::cout << "],\n  \"drones\": [";
        for (size_t i = 0; i < g.drones.size(); ++i) {
            const auto& d = g.drones[i];
            if (i > 0) std::cout << ",";
            std::cout << "{\"id\":" << d.id << ",\"x\":" << d.x << ",\"y\":" << d.y
                      << ",\"z\":" << d.z << ",\"battery\":" << d.battery
                      << ",\"cluster\":" << d.cluster_id << "}";
        }
        std::cout << "],\n  \"repaired_edges\": [";
        for (size_t i = 0; i < fr.repaired_edges.size(); ++i) {
            const auto& e = fr.repaired_edges[i];
            if (i > 0) std::cout << ",";
            std::cout << "{\"u\":" << e.u << ",\"v\":" << e.v << ",\"w\":" << e.weight << "}";
        }
        std::cout << "],\n  \"new_edges\": [";
        for (size_t i = 0; i < fr.new_edges_only.size(); ++i) {
            const auto& e = fr.new_edges_only[i];
            if (i > 0) std::cout << ",";
            std::cout << "{\"u\":" << e.u << ",\"v\":" << e.v << ",\"w\":" << e.weight << "}";
        }
        std::cout << "]\n}\n";
        return 0;
    }

    // Default: --mode demo
    int n = std::stoi(get_arg(args, "n", "500"));
    std::string formation = get_arg(args, "formation", "sphere");
    std::string algo = get_arg(args, "algo", "prim_binomial");
    std::string w_str = get_arg(args, "weight", "euclidean");
    int root_id = std::stoi(get_arg(args, "root", "0"));
    uint32_t seed = static_cast<uint32_t>(std::stoul(get_arg(args, "seed", "42")));
    int clusters = std::stoi(get_arg(args, "clusters", "4"));
    double def_r = suggested_radio_range(formation, n);
    double R = std::stod(get_arg(args, "range", std::to_string(def_r)));
    bool auto_conn = (get_arg(args, "auto_connect", "true") != "false");

    DroneGraph g;
    if (formation == "example6") {
        g = create_example6_graph();
    } else {
        auto drones = generate_formation(formation, n, seed, clusters);
        g = build_spatial_drone_graph(drones, R, parse_weight_model(w_str), root_id, auto_conn, 24);
    }

    MSTResult res;
    if (algo == "prim_binomial_cached") res = prim_binomial_heap<true>(g);
    else if (algo == "prim_binary") res = prim_binary_heap(g);
    else if (algo == "prim_fibonacci") res = prim_fibonacci_heap(g);
    else if (algo == "mst_mergeable_binomial") res = mst_mergeable_binomial_heap(g);
    else if (algo == "mst_mergeable_binary") res = mst_mergeable_binary_heap(g);
    else if (algo == "kruskal") res = kruskal_mst(g);
    else res = prim_binomial_heap<false>(g);

    print_demo_json(g, res, std::cout);
    return 0;
}
