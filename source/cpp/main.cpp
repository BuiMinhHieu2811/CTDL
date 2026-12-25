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

#include "algorithms.h"
#include "experiments.h"
#include "json_output.h"
#include "build_graph.h"
#include "formations.h"
#include "binary_heap.h"
#include "binomial_heap.h"
#include "mergeable_mst.h"
#include "prim.h"
#include "repair.h"

using std::cout;

// Đọc tham số dòng lệnh dạng: --ten gia_tri
struct Options {
    std::map<std::string, std::string> values;

    Options(int argc, char* argv[]) {
        for (int i = 1; i + 1 < argc; i += 2) values[std::string(argv[i]).substr(2)] = argv[i + 1];
    }
    std::string text(const std::string& name, const std::string& fallback) const {
        auto it = values.find(name);
        return it == values.end() ? fallback : it->second;
    }
    double number(const std::string& name, double fallback) const {
        auto it = values.find(name);
        return it == values.end() ? fallback : std::stod(it->second);
    }
};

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
    for (const BinomialNode* c = x->child; c != nullptr; c = c->sibling) drawTree(c, depth + 1);
}

void showExample() {
    DroneGraph g = exampleGraph();
    cout << std::fixed << std::setprecision(4);
    cout << "VÍ DỤ 6 DRONE: " << g.num_edges << " cạnh, tầm sóng " << g.radio_range << " m\n";
    double total = 0;

    primStepByStep(g, [&](const PrimStep& s, const BinomialHeap& Q) {
        if (s.step == 0) {
            cout << "\nBước 0: đưa cả 6 drone vào đống, khóa của D0 bằng 0\n";
        } else {
            cout << "\nBước " << s.step << ": rút D" << s.u;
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
        }
        cout << "   Đống nhị thức" << (Q.empty() ? " rỗng" : ":") << "\n";
        for (const BinomialNode* root = Q.head; root != nullptr; root = root->sibling) {
            cout << "    B" << root->degree << ":\n";
            drawTree(root, 0);
        }
    });
    cout << "\nTổng trọng số cây khung nhỏ nhất: " << total << " m\n";
}

// ----- Các chế độ phục vụ giao diện app.py -----

DroneGraph graphFromOptions(const Options& o, const std::string& formation, int n, int max_neighbors) {
    int clusters = (int)o.number("clusters", formation == "multi_cluster" && o.text("mode", "") == "merge" ? 6 : 4);
    std::vector<Drone> drones = makeFormation(formation, n, (unsigned)o.number("seed", 42), clusters);
    return buildGraph(drones, o.number("range", suggestedRange(formation, n)),
                      weightModelFrom(o.text("weight", "euclidean")), max_neighbors);
}

// Thẻ 1: một thuật toán trên một đàn drone
void demo(const Options& o) {
    DroneGraph g = graphFromOptions(o, o.text("formation", "sphere"), (int)o.number("n", 500), 24);
    std::string algorithm = o.text("algo", "prim_binomial");
    printTree(g, run(algorithm, g), algorithm);
}

// Thẻ 2: từng bước của Prim trên đồ thị nhỏ
void trace(const Options& o) {
    std::string formation = o.text("formation", "example6");
    DroneGraph g = formation == "example6" ? exampleGraph()
                                           : graphFromOptions(o, formation, (int)o.number("n", 12), 16);
    printTree(g, prim<BinomialHeap>(g), "prim_binomial");
    printTrace(g);
}

// Thẻ 3A: hợp nhất nhiều nhóm drone, so sánh hai loại đống
void merge(const Options& o) {
    DroneGraph g = graphFromOptions(o, "multi_cluster", (int)o.number("n", 1000), 20);
    SpanningTree a = mergeableMST<BinomialHeap>(g);
    SpanningTree b = mergeableMST<BinaryHeap>(g);
    cout << "\"num_vertices\":" << g.size() << ",\"num_edges\":" << g.num_edges
         << ",\"num_clusters\":" << (int)o.number("clusters", 6) << ",\"binomial_ms\":" << a.ms
         << ",\"binary_ms\":" << b.ms << ",\"speedup\":" << b.ms / a.ms
         << ",\"binomial_unions\":" << a.count.unions << ",\"binomial_links\":" << a.count.links
         << ",\"binary_comparisons\":" << b.count.comparisons
         << ",\"binomial_comparisons\":" << a.count.comparisons
         << ",\"total_weight\":" << a.total_weight << ",\n\"drones\":";
    printDrones(g);
    cout << ",\n\"mst_edges\":";
    printEdges(a.edges, g);
}

// Thẻ 3B: khôi phục khi drone hỏng
void fault(const Options& o) {
    int n = (int)o.number("n", 500);
    DroneGraph g = graphFromOptions(o, o.text("formation", "sphere"), n, 24);
    std::vector<int> failed = pickFailedDrones(n, o.number("fail_pct", 0.03), (unsigned)o.number("seed", 42) + 999);
    printRepair(g, repairTree(g, prim<BinomialHeap>(g), failed), failed);
}

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);   // để in được tiếng Việt
    Options options(argc, argv);
    std::string mode = options.text("mode", "example");

    if (mode == "example") {
        showExample();
    } else if (mode == "benchmark") {
        runAllExperiments(options.text("out", "results"));
    } else if (mode == "battery") {
        experimentBatteryFormations(options.text("out", "results"));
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
