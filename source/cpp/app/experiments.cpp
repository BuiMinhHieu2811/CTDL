// Mỗi hàm experiment... là một thí nghiệm, ghi ra một file CSV trong thư mục out.

#include "experiments.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>

#include "build_graph.h"
#include "formations.h"
#include "binary_heap.h"
#include "binomial_heap.h"
#include "fibonacci_heap.h"
#include "prim.h"
#include "prim_steps.h"
#include "repair.h"
#include "run_algorithm.h"

using std::string;
using std::vector;

// ----- Công cụ thống kê -----

static double mean(const vector<double>& v) {
    return std::accumulate(v.begin(), v.end(), 0.0) / v.size();
}

static double standardDeviation(const vector<double>& v) {
    double m = mean(v), sum = 0;
    for (double x : v) sum += (x - m) * (x - m);
    return std::sqrt(sum / (v.size() - 1));
}

static double median(vector<double> v) {
    std::sort(v.begin(), v.end());
    size_t mid = v.size() / 2;
    return v.size() % 2 == 1 ? v[mid] : (v[mid - 1] + v[mid]) / 2;
}

static double smallest(const vector<double>& v) { return *std::min_element(v.begin(), v.end()); }
static double largest(const vector<double>& v) { return *std::max_element(v.begin(), v.end()); }

// Chạy một thuật toán nhiều lần. Các lần khởi động đầu tiên không tính giờ.
struct Measurement {
    vector<double> ms;
    SpanningTree T;
    OpCount count;
};

static Measurement repeat(const string& algorithm, const DroneGraph& G, int warm_ups, int trials) {
    Measurement m;
    for (int i = 0; i < warm_ups; i++) run(algorithm, G);
    for (int i = 0; i < trials; i++) {
        RunResult R = run(algorithm, G);
        m.ms.push_back(R.ms);
        m.T = R.T;
        m.count = R.count;
    }
    return m;
}

// Bộ nhớ ước tính cho một phần tử: nút của đống + một ô trong bảng vị trí
static size_t bytesPerItem(const string& algorithm) {
    if (algorithm == "prim_binary") return sizeof(Item) + sizeof(int);
    if (algorithm == "prim_fibonacci") return sizeof(FibonacciNode) + sizeof(void*);
    return sizeof(BinomialNode) + sizeof(void*);
}

static int countRoots(const BinomialHeap& H) {
    int roots = 0;
    for (const BinomialNode* x = H.head; x != NIL; x = x->sibling) roots++;
    return roots;
}

// Số cây nhiều nhất từng có trong đống Q khi chạy Prim trên đồ thị G
static int mostTreesInPrim(const DroneGraph& G) {
    PrimState S = startPrim(G, G.root);
    int most = countRoots(S.Q);
    while (S.Q.head != NIL) {
        nextStep(G, S);
        most = std::max(most, countRoots(S.Q));
    }
    return most;
}

// ----- Thí nghiệm 1: tăng dần số drone trên đội hình cầu (Bảng 3.1) -----
static void experiment1(const string& out) {
    std::ofstream f(out + "/exp1_sparse_scaling.csv");
    f << "formation,N,E,algorithm,trials,mean_ms,std_ms,median_ms,min_ms,max_ms,total_weight,inserts,"
         "extract_mins,decrease_keys,unions,links,key_swaps,comparisons,max_root_len,est_heap_bytes\n";
    for (int n : {100, 250, 500, 1000, 2000, 3500, 5000, 7500, 10000}) {
        DroneGraph G = buildGraph(makeFormation("sphere", n, 42 + n), suggestedRange("sphere", n));
        int trials = n <= 5000 ? 15 : 8;
        int most_trees = mostTreesInPrim(G);          // chỉ có nghĩa với đống nhị thức
        for (string algorithm : {"prim_binomial", "prim_binomial_cached", "prim_binary", "prim_fibonacci"}) {
            Measurement m = repeat(algorithm, G, 2, trials);
            const OpCount& c = m.count;
            bool is_binomial = algorithm == "prim_binomial" || algorithm == "prim_binomial_cached";
            f << std::fixed << std::setprecision(5) << "sphere," << n << "," << G.num_edges << ","
              << algorithm << "," << trials << "," << mean(m.ms) << "," << standardDeviation(m.ms) << ","
              << median(m.ms) << "," << smallest(m.ms) << "," << largest(m.ms) << ","
              << std::setprecision(4) << m.T.total_weight << "," << c.inserts << "," << c.extract_mins
              << "," << c.decrease_keys << "," << c.unions << "," << c.links << "," << c.key_swaps << ","
              << c.comparisons << "," << (is_binomial ? std::to_string(most_trees) : "") << ","
              << n * bytesPerItem(algorithm) << "\n";
        }
    }
}

// ----- Thí nghiệm 2: tăng dần mật độ cạnh (Bảng 3.2) -----
static void experiment2(const string& out) {
    std::ofstream f(out + "/exp2_density_impact.csv");
    f << "N,density,E,algorithm,trials,mean_ms,std_ms,decrease_keys,comparisons\n";
    const int n = 1000, trials = 10;
    vector<Drone> drones = makeFormation("random3d", n, 777);
    for (double density : {0.02, 0.05, 0.15, 0.30, 0.50, 0.80}) {
        DroneGraph G = buildDenseGraph(drones, density, 1000 + (unsigned)(density * 1000));
        for (string algorithm : {"prim_binomial", "prim_binary", "prim_fibonacci"}) {
            Measurement m = repeat(algorithm, G, 1, trials);
            f << std::fixed << std::setprecision(2) << n << "," << density << "," << G.num_edges << ","
              << algorithm << "," << trials << "," << std::setprecision(5) << mean(m.ms) << ","
              << standardDeviation(m.ms) << "," << m.count.decrease_keys << ","
              << m.count.comparisons << "\n";
        }
    }
}

// ----- Thí nghiệm 3A: gộp lần lượt nhiều đống nhỏ (50 phần tử) vào một đống lớn (Bảng 3.3) -----
static const int CLUSTER_SIZE = 50;

// Trả về thời gian gộp (ms). Bộ đếm op chỉ tính phần gộp, không tính phần chèn ban đầu.
static double timeBinomialUnion(const vector<double>& keys) {
    int clusters = keys.size() / CLUSTER_SIZE;
    vector<BinomialHeap> heaps(clusters);
    for (int i = 0; i < (int)keys.size(); i++) BINOMIAL_HEAP_INSERT(heaps[i / CLUSTER_SIZE], newNode(keys[i], i));

    op = OpCount();
    double start = nowMs();
    BinomialHeap H = heaps[0];
    for (int c = 1; c < clusters; c++) H = BINOMIAL_HEAP_UNION(H, heaps[c]);
    double elapsed = nowMs() - start;

    freeHeap(H);
    return elapsed;
}

static double timeBinaryUnion(const vector<double>& keys) {
    int clusters = keys.size() / CLUSTER_SIZE;
    vector<BinaryHeap> heaps(clusters);
    for (int i = 0; i < (int)keys.size(); i++) binaryInsert(heaps[i / CLUSTER_SIZE], keys[i], i);

    op = OpCount();
    double start = nowMs();
    for (int c = 1; c < clusters; c++) binaryUnion(heaps[0], heaps[c]);
    return nowMs() - start;
}

static void measureUnion(std::ofstream& f, const string& heap_type, const vector<double>& keys) {
    const int trials = 10;
    vector<double> ms;
    for (int trial = 0; trial <= trials; trial++) {
        double elapsed = heap_type == "binomial" ? timeBinomialUnion(keys) : timeBinaryUnion(keys);
        if (trial > 0) ms.push_back(elapsed);     // lần đầu là khởi động, không tính
    }
    f << std::fixed << std::setprecision(5) << keys.size() << "," << keys.size() / CLUSTER_SIZE << ","
      << CLUSTER_SIZE << "," << heap_type << "," << trials << "," << mean(ms) << ","
      << standardDeviation(ms) << "," << op.unions << "," << op.links << "," << op.comparisons << "\n";
}

static void experiment3A(const string& out) {
    std::ofstream f(out + "/exp3a_union_micro.csv");
    f << "total_elements,num_clusters,cluster_size,heap_type,trials,mean_ms,std_ms,unions,links,comparisons\n";
    for (int n : {1000, 2000, 5000, 10000, 20000, 40000}) {
        std::mt19937 rng(2026 + n);
        std::uniform_real_distribution<double> random_key(1.0, 1000.0);
        vector<double> keys;
        for (int i = 0; i < n; i++) keys.push_back(random_key(rng));
        measureUnion(f, "binomial", keys);
        measureUnion(f, "binary", keys);
    }
}

// ----- Thí nghiệm 3B: cây khung bằng cách hợp nhất nhiều đống cạnh (Bảng 3.4) -----
static void experiment3B(const string& out) {
    std::ofstream f(out + "/exp3b_mst_mergeable.csv");
    f << "N,E,algorithm,trials,mean_ms,std_ms,unions,links,comparisons,total_weight\n";
    for (int n : {200, 500, 1000, 1500, 2500, 4000}) {
        DroneGraph G = buildGraph(makeFormation("multi_cluster", n, 303 + n, 6),
                                  suggestedRange("multi_cluster", n), WeightModel::Euclidean, 20);
        int trials = n <= 1500 ? 10 : 5;
        for (string algorithm : {"mst_mergeable_binomial", "mst_mergeable_binary"}) {
            Measurement m = repeat(algorithm, G, 0, trials);
            const OpCount& c = m.count;
            f << std::fixed << std::setprecision(5) << n << "," << G.num_edges << "," << algorithm << ","
              << trials << "," << mean(m.ms) << "," << standardDeviation(m.ms) << "," << c.unions << ","
              << c.links << "," << c.comparisons << "," << std::setprecision(4) << m.T.total_weight << "\n";
        }
    }
}

// ----- Thí nghiệm 4: tính chất của đống nhị thức khi chèn liên tiếp (Bảng 3.5) -----
static void experiment4(const string& out) {
    std::ofstream f(out + "/exp4a_binomial_properties.csv");
    f << "N,theory_max_trees,observed_max_trees,total_links_on_n_inserts,avg_links_per_insert,"
         "avg_union_steps_per_insert\n";
    for (int n : {64, 127, 255, 500, 1000, 2047, 4095, 5000, 8191, 10000}) {
        std::mt19937 rng(99 + n);
        std::uniform_real_distribution<double> random_key(1.0, 10000.0);
        BinomialHeap H = MAKE_BINOMIAL_HEAP();
        int most_trees = 0;
        op = OpCount();
        for (int i = 0; i < n; i++) {
            BINOMIAL_HEAP_INSERT(H, newNode(random_key(rng), i));
            most_trees = std::max(most_trees, countRoots(H));
        }
        freeHeap(H);
        f << std::fixed << std::setprecision(5) << n << "," << (int)std::log2(n) + 1 << ","
          << most_trees << "," << op.links << "," << (double)op.links / n << ","
          << (double)op.union_steps / n << "\n";
    }
}

// ----- Phần IV: trọng số có xét pin, trên đội hình cầu (Bảng 4.1) -----
static const double LOW_BATTERY = 0.35;

static void experimentBattery(const string& out) {
    std::ofstream f(out + "/exp4b_battery_awareness.csv");
    f << "N,weight_model,total_distance,max_hop_depth,max_degree,low_batt_avg_degree,low_batt_max_degree,"
         "low_batt_relay_count\n";
    for (int n : {500, 1000, 2000, 5000}) {
        vector<Drone> drones = makeFormation("sphere", n, 555 + n);
        for (WeightModel model : {WeightModel::Euclidean, WeightModel::RFPathLoss, WeightModel::EnergyBattery}) {
            DroneGraph G = buildGraph(drones, suggestedRange("sphere", n), model);
            TreeMetrics m = measure(MST_PRIM(G, G.root), G);

            int weak = 0, weak_degrees = 0, weak_max = 0, weak_relays = 0;   // các drone pin yếu
            for (const Drone& d : drones) {
                if (d.battery >= LOW_BATTERY) continue;
                weak++;
                weak_degrees += m.degree[d.id];
                weak_max = std::max(weak_max, m.degree[d.id]);
                if (m.degree[d.id] >= 2) weak_relays++;                      // phải chuyển tiếp cho drone khác
            }
            f << std::fixed << std::setprecision(3) << n << "," << nameOf(model) << "," << m.total_distance
              << "," << m.max_depth << "," << m.max_degree << "," << std::setprecision(4)
              << (double)weak_degrees / weak << "," << weak_max << "," << weak_relays << "\n";
        }
    }
}

// ----- Phần IV: trọng số có xét pin, trên cả 5 đội hình (Bảng 4.2). Không đo thời gian. -----
void experimentBatteryFormations(const string& out) {
    std::ofstream f(out + "/exp4d_battery_formations.csv");
    f << "formation,beta,seeds,low_batt_avg,relay_euclid_avg,relay_energy_avg,relay_change_pct,"
         "length_change_pct,depth_change_pct,depth_change_min_pct,depth_change_max_pct\n";
    const int n = 1000, seeds = 20;
    for (string formation : {"sphere", "grid3d", "multi_cluster", "helix", "random3d"}) {
        double range = suggestedRange(formation, n);
        for (double beta : {0.3, 0.6, 0.9}) {
            double weak = 0, relays_before = 0, relays_after = 0;
            vector<double> length_change, depth_change;
            for (int seed = 7000; seed < 7000 + seeds; seed++) {
                vector<Drone> drones = makeFormation(formation, n, seed);
                DroneGraph G1 = buildGraph(drones, range, WeightModel::Euclidean, 24, beta);
                DroneGraph G2 = buildGraph(drones, range, WeightModel::EnergyBattery, 24, beta);
                TreeMetrics before = measure(MST_PRIM(G1, G1.root), G1);
                TreeMetrics after = measure(MST_PRIM(G2, G2.root), G2);
                for (const Drone& d : drones) {
                    if (d.battery >= LOW_BATTERY) continue;
                    weak++;
                    if (before.degree[d.id] >= 2) relays_before++;
                    if (after.degree[d.id] >= 2) relays_after++;
                }
                length_change.push_back((after.total_distance / before.total_distance - 1) * 100);
                depth_change.push_back(((double)after.max_depth / before.max_depth - 1) * 100);
            }
            f << std::fixed << std::setprecision(1) << formation << "," << beta << "," << seeds << ","
              << std::setprecision(2) << weak / seeds << "," << relays_before / seeds << ","
              << relays_after / seeds << "," << (relays_after / relays_before - 1) * 100 << ","
              << mean(length_change) << "," << mean(depth_change) << "," << smallest(depth_change) << ","
              << largest(depth_change) << "\n";
        }
    }
}

// ----- Phần IV: khôi phục khi drone hỏng (Bảng 4.3) -----
static void experimentRepair(const string& out) {
    std::ofstream f(out + "/exp4c_fault_recovery.csv");
    f << "N,fail_pct,failed_count,detached_components,new_bridges,local_repair_ms,full_recompute_ms,"
         "speedup,weight_gap_pct\n";
    for (int n : {1000, 2000, 5000}) {
        DroneGraph G = buildGraph(makeFormation("sphere", n, 808 + n), suggestedRange("sphere", n));
        SpanningTree old_tree = MST_PRIM(G, G.root);
        for (double percent : {0.005, 0.01, 0.02, 0.05}) {
            vector<int> failed = pickFailedDrones(n, percent, 9000 + n + (int)std::round(n * percent));
            vector<char> is_failed = markFailed(n, failed);
            DroneGraph rest = removeFailed(G, is_failed);
            vector<double> repair_ms, recompute_ms;
            RepairResult R;
            RunResult recomputed;
            for (int i = 0; i < 10; i++) {
                double start = nowMs();
                R = repairTree(G, old_tree, is_failed);
                repair_ms.push_back(nowMs() - start);

                recomputed = run("prim_binomial", rest);
                recompute_ms.push_back(recomputed.ms);
            }
            double gap = (R.T.total_weight / recomputed.T.total_weight - 1) * 100;
            f << std::fixed << std::setprecision(3) << n << "," << percent * 100 << "," << failed.size() << ","
              << R.pieces << "," << R.new_edges.size() << "," << std::setprecision(5) << mean(repair_ms)
              << "," << mean(recompute_ms) << "," << std::setprecision(3)
              << mean(recompute_ms) / mean(repair_ms) << "," << gap << "\n";
        }
    }
}

void runAllExperiments(const string& out) {
    std::cerr << "Thi nghiem 1...\n";
    experiment1(out);
    std::cerr << "Thi nghiem 2...\n";
    experiment2(out);
    std::cerr << "Thi nghiem 3A, 3B...\n";
    experiment3A(out);
    experiment3B(out);
    std::cerr << "Thi nghiem 4...\n";
    experiment4(out);
    std::cerr << "Phan IV: pin va khoi phuc su co...\n";
    experimentBattery(out);
    experimentRepair(out);
    experimentBatteryFormations(out);
    std::cerr << "Xong. Ket qua nam trong " << out << "\n";
}
