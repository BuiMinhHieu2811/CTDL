// CHƯƠNG TRÌNH CHÍNH
//
//   drone_mst.exe                               chạy ví dụ 6 drone (mục 1.5), in từng bước
//   drone_mst.exe --mode benchmark --out DIR    chạy lại toàn bộ thí nghiệm
//   drone_mst.exe --mode battery   --out DIR    chỉ chạy lại Bảng 4.2
//   drone_mst.exe --mode demo | trace | merge | fault      in JSON cho giao diện app.py

#include <windows.h>

#include <iomanip>
#include <iostream>
#include <map>
#include <string>

#include "binomial_heap.h"
#include "build_graph.h"
#include "experiments.h"
#include "formations.h"
#include "json_output.h"
#include "prim.h"
#include "prim_steps.h"
#include "repair.h"
#include "run_algorithm.h"

using std::cout;

// ----- Tham số dòng lệnh, dạng: --ten gia_tri -----

typedef std::map<std::string, std::string> Options;     // tên -> giá trị

Options readOptions(int argc, char* argv[]) {
    Options o;
    for (int i = 1; i + 1 < argc; i += 2) o[std::string(argv[i]).substr(2)] = argv[i + 1];
    return o;
}

// Lấy giá trị của một tham số; nếu người dùng không ghi thì lấy giá trị mặc định
std::string textOption(const Options& o, const std::string& name, const std::string& fallback) {
    return o.count(name) ? o.at(name) : fallback;
}

double numberOption(const Options& o, const std::string& name, double fallback) {
    return o.count(name) ? std::stod(o.at(name)) : fallback;
}

// ----- Ví dụ 6 drone, in ra màn hình cho người đọc -----

void printKey(double key) {
    if (key == INF) cout << "vô cùng";
    else cout << key;
}

// In cây nhị thức: con thụt vào sâu hơn cha
void drawTree(const BinomialNode* x, int depth) {
    cout << "      " << std::string(depth * 3, ' ') << (depth > 0 ? "└─ " : "") << "D" << x->id << " (";
    printKey(x->key);
    cout << ")\n";
    for (const BinomialNode* c = x->child; c != NIL; c = c->sibling) drawTree(c, depth + 1);
}

void drawHeap(const BinomialHeap& H) {
    cout << "   Đống nhị thức" << (H.head == NIL ? " rỗng" : ":") << "\n";
    for (const BinomialNode* x = H.head; x != NIL; x = x->sibling) {
        cout << "    B" << x->degree << ":\n";
        drawTree(x, 0);
    }
}

void showExample() {
    DroneGraph G = exampleGraph();
    cout << std::fixed << std::setprecision(4);
    cout << "VÍ DỤ 6 DRONE: " << G.num_edges << " cạnh, tầm sóng " << G.radio_range << " m\n";

    PrimState S = startPrim(G, G.root);
    cout << "\nBước 0: đưa cả 6 drone vào đống, khóa của D0 bằng 0\n";
    drawHeap(S.Q);

    double total = 0;
    for (int number = 1; S.Q.head != NIL; number++) {
        PrimStep s = nextStep(G, S);
        cout << "\nBước " << number << ": rút D" << s.u;
        if (s.parent != -1) {
            total += s.weight;
            cout << ", thêm cạnh D" << s.parent << "-D" << s.u << " dài " << s.weight;
        }
        cout << ", tổng = " << total << "\n";
        if (!s.decreased.empty()) {
            cout << "   Giảm khóa:";
            for (int v : s.decreased) cout << " D" << v;
            cout << "\n";
        }
        drawHeap(S.Q);
    }
    cout << "\nTổng trọng số cây khung nhỏ nhất: " << total << " m\n";
}

// ----- Các chế độ phục vụ giao diện app.py -----

DroneGraph graphFromOptions(const Options& o, const std::string& formation, int n, int max_neighbors) {
    int clusters = (int)numberOption(o, "clusters", formation == "multi_cluster" && textOption(o, "mode", "") == "merge" ? 6 : 4);
    std::vector<Drone> drones = makeFormation(formation, n, (unsigned)numberOption(o, "seed", 42), clusters);
    return buildGraph(drones, numberOption(o, "range", suggestedRange(formation, n)),
                      weightModelFrom(textOption(o, "weight", "euclidean")), max_neighbors);
}

// Thẻ 1: một thuật toán trên một đàn drone
void demo(const Options& o) {
    DroneGraph G = graphFromOptions(o, textOption(o, "formation", "sphere"), (int)numberOption(o, "n", 500), 24);
    std::string algorithm = textOption(o, "algo", "prim_binomial");
    printResult(G, run(algorithm, G), algorithm);
}

// Thẻ 2: từng bước của Prim trên đồ thị nhỏ
void trace(const Options& o) {
    std::string formation = textOption(o, "formation", "example6");
    DroneGraph G = formation == "example6" ? exampleGraph()
                                           : graphFromOptions(o, formation, (int)numberOption(o, "n", 12), 16);
    printResult(G, run("prim_binomial", G), "prim_binomial");
    printTrace(G);
}

// Thẻ 3A: hợp nhất nhiều nhóm drone, so sánh hai loại đống
void merge(const Options& o) {
    DroneGraph G = graphFromOptions(o, "multi_cluster", (int)numberOption(o, "n", 1000), 20);
    RunResult a = run("mst_mergeable_binomial", G);
    RunResult b = run("mst_mergeable_binary", G);
    cout << "\"num_vertices\":" << numDrones(G) << ",\"num_edges\":" << G.num_edges
         << ",\"num_clusters\":" << (int)numberOption(o, "clusters", 6) << ",\"binomial_ms\":" << a.ms
         << ",\"binary_ms\":" << b.ms << ",\"speedup\":" << b.ms / a.ms
         << ",\"binomial_unions\":" << a.count.unions << ",\"binomial_links\":" << a.count.links
         << ",\"binary_comparisons\":" << b.count.comparisons
         << ",\"binomial_comparisons\":" << a.count.comparisons
         << ",\"total_weight\":" << a.T.total_weight << ",\n\"drones\":";
    printDrones(G);
    cout << ",\n\"mst_edges\":";
    printEdges(a.T.edges, G);
}

// Thẻ 3B: khôi phục khi drone hỏng, so với chạy lại Prim từ đầu
void fault(const Options& o) {
    int n = (int)numberOption(o, "n", 500);
    DroneGraph G = graphFromOptions(o, textOption(o, "formation", "sphere"), n, 24);
    SpanningTree old_tree = MST_PRIM(G, G.root);
    std::vector<int> failed_ids = pickFailedDrones(n, numberOption(o, "fail_pct", 0.03), (unsigned)numberOption(o, "seed", 42) + 999);
    std::vector<char> failed = markFailed(n, failed_ids);

    double start = nowMs();
    RepairResult R = repairTree(G, old_tree, failed);
    double repair_ms = nowMs() - start;
    RunResult recomputed = run("prim_binomial", removeFailed(G, failed));

    cout << "\"total_drones\":" << n << ",\"failed_count\":" << failed_ids.size()
         << ",\"detached_components\":" << R.pieces << ",\"surviving_edges_kept\":" << R.kept_edges
         << ",\"new_bridge_edges_added\":" << R.new_edges.size()
         << ",\"local_repair_ms\":" << repair_ms << ",\"full_recompute_ms\":" << recomputed.ms
         << ",\"local_repair_weight\":" << R.T.total_weight
         << ",\"full_recompute_weight\":" << recomputed.T.total_weight
         << ",\"recovered_vertices\":" << measure(R.T, G).reached << ",\n\"failed_ids\":";
    printNumbers(failed_ids);
    cout << ",\n\"drones\":";
    printDrones(G);
    cout << ",\n\"repaired_edges\":";
    printEdges(R.T.edges, G);
    cout << ",\n\"new_edges\":";
    printEdges(R.new_edges, G);
}

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);   // để in được tiếng Việt
    Options options = readOptions(argc, argv);
    std::string mode = textOption(options, "mode", "example");

    if (mode == "example") {
        showExample();
    } else if (mode == "benchmark") {
        runAllExperiments(textOption(options, "out", "results"));
    } else if (mode == "battery") {
        experimentBatteryFormations(textOption(options, "out", "results"));
    } else {
        cout << std::fixed << std::setprecision(4) << "{\n";
        if (mode == "demo") demo(options);
        else if (mode == "trace") trace(options);
        else if (mode == "merge") merge(options);
        else if (mode == "fault") fault(options);
        else {
            std::cerr << "Khong co che do: " << mode << "\n";
            return 1;
        }
        cout << "\n}\n";
    }
    return 0;
}
