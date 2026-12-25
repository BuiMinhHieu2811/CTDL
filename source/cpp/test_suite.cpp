// BỘ KIỂM THỬ: chạy test_suite.exe, mọi dòng phải hiện [PASS].

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

#include "algorithms.h"
#include "build_graph.h"
#include "formations.h"
#include "binomial_heap.h"
#include "min_cached_heap.h"
#include "disjoint_set.h"
#include "kruskal.h"
#include "mergeable_mst.h"
#include "prim.h"
#include "repair.h"

void check(bool ok, const std::string& what) {
    if (ok) return;
    std::cout << "[FAIL] " << what << "\n";
    std::exit(1);
}

bool same(double a, double b) { return std::fabs(a - b) < 1e-6; }

// ----- Kiểm tra một đống có đúng là đống nhị thức hợp lệ không -----

// Cây gốc x phải là cây bậc k: có đúng k con, bậc lần lượt k-1, ..., 1, 0. Trả về số nút.
int checkTree(const BinomialNode* x, int k) {
    check(x->degree == k, "sai bac cua nut");
    int nodes = 1;
    int expected = k - 1;
    for (const BinomialNode* c = x->child; c != nullptr; c = c->sibling) {
        check(c->p == x, "con tro cha sai");
        check(c->key >= x->key, "khoa cua con nho hon khoa cua cha");
        check(expected >= 0, "thua con");
        nodes += checkTree(c, expected);
        expected--;
    }
    check(expected == -1, "thieu con");
    return nodes;
}

void checkHeap(const BinomialHeap& H, int n) {
    int total = 0, trees = 0, previous_degree = -1;
    for (const BinomialNode* root = H.head; root != nullptr; root = root->sibling) {
        check(root->p == nullptr, "goc khong duoc co cha");
        check(root->degree > previous_degree, "bac cua cac goc phai tang dan");
        previous_degree = root->degree;
        int nodes = checkTree(root, root->degree);
        check(nodes == 1 << root->degree, "cay B_k phai co 2^k nut");
        total += nodes;
        trees++;
    }
    check(total == n, "sai tong so phan tu");
    if (n > 0) check(trees <= (int)std::log2(n) + 1, "qua nhieu cay");
}

// ----- 1. Thao tác ngẫu nhiên, đối chiếu với std::map -----
template <class Heap>
void testRandomOperations(const std::string& name, unsigned seed) {
    const int max_id = 400;
    Heap H(max_id);
    std::map<int, double> expected;     // expected[id] = khóa đúng
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> random_key(1.0, 1000.0);

    auto smallestKey = [&]() {
        double best = INF;
        for (const auto& pair : expected) best = std::min(best, pair.second);
        return best;
    };

    for (int step = 0; step < 6000; step++) {
        int operation = rng() % 100;
        int id = rng() % max_id;
        bool exists = expected.count(id) > 0;

        if (operation < 40 && !exists) {
            double key = random_key(rng);
            H.insert(key, id);
            expected[id] = key;
        } else if (operation >= 40 && operation < 70 && exists) {
            expected[id] *= 0.5;
            H.decreaseKey(id, expected[id]);
        } else if (operation >= 70 && operation < 90 && !expected.empty()) {
            Item min = H.extractMin();
            check(min.key == smallestKey(), name + ": EXTRACT-MIN khong lay ra khoa nho nhat");
            check(expected[min.id] == min.key, name + ": EXTRACT-MIN tra ve sai ma so");
            expected.erase(min.id);
        } else if (operation >= 90 && exists) {
            H.remove(id);
            expected.erase(id);
        }

        if (step % 25 == 0) {
            checkHeap(H, (int)expected.size());
            for (int i = 0; i < max_id; i++) {
                bool should_exist = expected.count(i) > 0;
                check((H.node_ptr[i] != nullptr) == should_exist, name + ": node_ptr sai");
                if (should_exist) {
                    check(H.node_ptr[i]->id == i && H.node_ptr[i]->key == expected[i], name + ": node_ptr tro nham nut");
                }
            }
            if (!expected.empty()) check(H.minimum()->key == smallestKey(), name + ": MINIMUM sai");
        }
    }
    std::cout << "[PASS] " << name << ": 6000 thao tac ngau nhien\n";
}

// ----- 2. UNION hai đống 500 và 737 phần tử -----
void testUnion() {
    BinomialHeap H1, H2;
    std::vector<double> keys;
    std::mt19937 rng(12345);
    std::uniform_real_distribution<double> random_key(0.0, 5000.0);
    for (int i = 0; i < 1237; i++) {
        keys.push_back(random_key(rng));
        (i < 500 ? H1 : H2).insert(keys[i], i);
    }
    H1.unite(H2);
    check(H2.empty(), "sau UNION, dong thu hai phai rong");
    checkHeap(H1, 1237);

    std::sort(keys.begin(), keys.end());
    for (double key : keys) check(H1.extractMin().key == key, "sau UNION, thu tu rut ra bi sai");
    check(H1.empty(), "rut het ma dong chua rong");
    std::cout << "[PASS] UNION: 500 + 737 phan tu\n";
}

// ----- 3. Bảy thuật toán phải cho cùng tổng trọng số trên 26 đồ thị -----
void compareAlgorithms(const DroneGraph& g, const std::string& name) {
    double correct = kruskal(g).total_weight;
    for (std::string algorithm : {"prim_binomial", "prim_binomial_cached", "prim_binary", "prim_fibonacci",
                                  "mst_mergeable_binomial", "mst_mergeable_binary"}) {
        SpanningTree tree = run(algorithm, g);
        check((int)tree.edges.size() == g.size() - 1, name + ", " + algorithm + ": sai so canh");
        check(same(tree.total_weight, correct), name + ", " + algorithm + ": sai tong trong so");
        DisjointSet groups(g.size());
        for (const TreeEdge& e : tree.edges) check(groups.unite(e.u, e.v), name + ", " + algorithm + ": co vong");
    }
}

void testAlgorithms() {
    compareAlgorithms(exampleGraph(), "vi du 6 drone");
    for (std::string formation : {"sphere", "helix", "grid3d", "multi_cluster", "random3d"}) {
        for (WeightModel model : {WeightModel::Euclidean, WeightModel::RFPathLoss, WeightModel::EnergyBattery}) {
            DroneGraph g = buildGraph(makeFormation(formation, 120), suggestedRange(formation, 120), model, 20);
            compareAlgorithms(g, formation + " " + nameOf(model));
        }
    }
    for (int i = 0; i < 10; i++) {
        compareAlgorithms(buildDenseGraph(makeFormation("random3d", 60, 100 + i), 0.4, 200 + i), "do thi day");
    }
    std::cout << "[PASS] 7 thuat toan cho cung ket qua tren 26 do thi\n";
}

// ----- 4. Các trường hợp biên -----
void testEdgeCases() {
    DroneGraph one({{0, 0, 0, 10}}, 10.0);
    check(prim<BinomialHeap>(one).edges.empty(), "1 drone thi khong co canh nao");
    check(measure(prim<BinomialHeap>(one), one).reached == 1, "1 drone thi dem duoc 1");

    // Hai cặp drone cách xa nhau, không liên lạc được
    DroneGraph two_pairs({{0, 0, 0, 10}, {1, 5, 0, 10}, {2, 500, 0, 10}, {3, 505, 0, 10}}, 10.0);
    two_pairs.addEdge(0, 1);
    two_pairs.addEdge(2, 3);
    SpanningTree a = prim<BinomialHeap>(two_pairs);
    check(a.edges.size() == 1 && same(a.total_weight, 5), "Prim chi noi phan co drone chi huy");
    check(measure(a, two_pairs).reached == 2, "chi 2 drone nhan duoc lenh");
    SpanningTree b = mergeableMST<BinomialHeap>(two_pairs);
    check(b.edges.size() == 2 && same(b.total_weight, 10), "hop nhat dong canh phai cho rung gom 2 cay");

    // Hỏng 5 trong 200 drone
    DroneGraph g = buildGraph(makeFormation("sphere", 200), 26.0);
    RepairResult r = repairTree(g, prim<BinomialHeap>(g), {5, 17, 42, 88, 120});
    check(r.reconnected == 195, "195 drone con song phai noi lai duoc het");
    check(same(r.repaired.total_weight, r.recomputed.total_weight), "cay khoi phuc phai toi uu");
    std::cout << "[PASS] Truong hop bien: 1 drone, do thi roi, drone hong\n";
}

// ----- 5. Bộ đếm và ví dụ 6 drone -----
void testCountersAndExample() {
    BinomialHeap H;
    for (int i = 0; i < 1000; i++) H.insert((i * 7919) % 1000, i);
    check(H.count.links == 994, "chen 1000 phan tu can dung 994 phep LINK");   // 1000 - số bit 1 của 1000
    check(H.count.comparisons == H.count.links, "moi phep LINK ung voi dung mot phep so sanh khoa");

    DroneGraph g = exampleGraph();
    check(g.num_edges == 11, "vi du 6 drone phai co 11 canh");
    check(std::fabs(prim<BinomialHeap>(g).total_weight - 31.2094) < 1e-4, "vi du 6 drone phai co tong 31,2094");
    std::vector<int> order;
    primStepByStep(g, [&](const PrimStep& s, const BinomialHeap&) { order.push_back(s.u); });
    check(order == std::vector<int>({-1, 0, 1, 4, 3, 2, 5}), "sai thu tu rut trong vi du 6 drone");
    std::cout << "[PASS] Bo dem va vi du 6 drone\n";
}

int main() {
    testRandomOperations<BinomialHeap>("Dong nhi thuc", 1978);
    testRandomOperations<MinCachedBinomialHeap>("Bien the luu goc nho nhat", 2026);
    testUnion();
    testAlgorithms();
    testEdgeCases();
    testCountersAndExample();
    std::cout << "=== TAT CA DEU DAT ===\n";
    return 0;
}
