// BỘ KIỂM THỬ: chạy test_suite.exe, mọi dòng phải hiện [PASS].

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

#include "build_graph.h"
#include "formations.h"
#include "binomial_heap.h"
#include "min_cached_heap.h"
#include "disjoint_sets.h"
#include "kruskal.h"
#include "mergeable_mst.h"
#include "prim.h"
#include "prim_steps.h"
#include "repair.h"
#include "run_algorithm.h"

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
    for (const BinomialNode* c = x->child; c != NIL; c = c->sibling) {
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
    for (const BinomialNode* root = H.head; root != NIL; root = root->sibling) {
        check(root->p == NIL, "goc khong duoc co cha");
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

double smallestKey(const std::map<int, double>& expected) {
    double best = INF;
    for (const auto& pair : expected) best = std::min(best, pair.second);
    return best;
}

// cached = false: thử đống nhị thức.  cached = true: thử biến thể lưu gốc nhỏ nhất.
void testRandomOperations(bool cached, unsigned seed) {
    const std::string name = cached ? "Bien the luu goc nho nhat" : "Dong nhi thuc";
    const int max_id = 400;
    MinCachedHeap C;                    // C.H là đống nhị thức; C.min chỉ dùng khi cached = true
    std::vector<BinomialNode*> node_ptr(max_id, NIL);
    std::map<int, double> expected;     // expected[id] = khóa đúng
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> random_key(1.0, 1000.0);

    for (int step = 0; step < 6000; step++) {
        int operation = rng() % 100;
        int id = rng() % max_id;
        bool exists = expected.count(id) > 0;

        if (operation < 40 && !exists) {                                      // INSERT
            double key = random_key(rng);
            node_ptr[id] = newNode(key, id);
            if (cached) minCachedInsert(C, node_ptr[id]);
            else BINOMIAL_HEAP_INSERT(C.H, node_ptr[id]);
            expected[id] = key;
        } else if (operation >= 40 && operation < 70 && exists) {             // DECREASE-KEY
            expected[id] *= 0.5;
            if (cached) minCachedDecreaseKey(C, node_ptr[id], expected[id], node_ptr);
            else BINOMIAL_HEAP_DECREASE_KEY(C.H, node_ptr[id], expected[id], node_ptr);
        } else if (operation >= 70 && operation < 90 && !expected.empty()) {  // EXTRACT-MIN
            BinomialNode* x = cached ? minCachedExtractMin(C) : BINOMIAL_HEAP_EXTRACT_MIN(C.H);
            check(x->key == smallestKey(expected), name + ": EXTRACT-MIN khong lay ra khoa nho nhat");
            check(expected[x->id] == x->key, name + ": EXTRACT-MIN tra ve sai ma so");
            expected.erase(x->id);
            node_ptr[x->id] = NIL;
            delete x;
        } else if (operation >= 90 && exists) {                               // DELETE
            if (cached) {
                minCachedDecreaseKey(C, node_ptr[id], -INF, node_ptr);
                delete minCachedExtractMin(C);
            } else {
                BINOMIAL_HEAP_DELETE(C.H, node_ptr[id], node_ptr);
            }
            expected.erase(id);
            node_ptr[id] = NIL;
        }

        if (step % 25 == 0) {
            checkHeap(C.H, expected.size());
            for (const auto& pair : expected) {
                const BinomialNode* x = node_ptr[pair.first];
                check(x->id == pair.first && x->key == pair.second, name + ": node_ptr tro nham nut");
            }
            if (!expected.empty()) {
                const BinomialNode* y = cached ? minCachedMinimum(C) : BINOMIAL_HEAP_MINIMUM(C.H);
                check(y->key == smallestKey(expected), name + ": MINIMUM sai");
            }
        }
    }
    freeHeap(C.H);
    std::cout << "[PASS] " << name << ": 6000 thao tac ngau nhien\n";
}

// ----- 2. UNION hai đống 500 và 737 phần tử -----
void testUnion() {
    BinomialHeap H1 = MAKE_BINOMIAL_HEAP();
    BinomialHeap H2 = MAKE_BINOMIAL_HEAP();
    std::vector<double> keys;
    std::mt19937 rng(12345);
    std::uniform_real_distribution<double> random_key(0.0, 5000.0);
    for (int i = 0; i < 1237; i++) {
        keys.push_back(random_key(rng));
        BINOMIAL_HEAP_INSERT(i < 500 ? H1 : H2, newNode(keys[i], i));
    }
    BinomialHeap H = BINOMIAL_HEAP_UNION(H1, H2);
    check(H1.head == NIL && H2.head == NIL, "sau UNION, H1 va H2 phai bi huy");
    checkHeap(H, 1237);

    std::sort(keys.begin(), keys.end());
    for (double key : keys) {
        BinomialNode* x = BINOMIAL_HEAP_EXTRACT_MIN(H);
        check(x->key == key, "sau UNION, thu tu rut ra bi sai");
        delete x;
    }
    check(H.head == NIL, "rut het ma dong chua rong");
    std::cout << "[PASS] UNION: 500 + 737 phan tu\n";
}

// ----- 3. Bảy thuật toán phải cho cùng tổng trọng số trên 26 đồ thị -----
void compareAlgorithms(const DroneGraph& G, const std::string& name) {
    double correct = kruskal(G).total_weight;
    for (std::string algorithm : {"prim_binomial", "prim_binomial_cached", "prim_binary", "prim_fibonacci",
                                  "mst_mergeable_binomial", "mst_mergeable_binary"}) {
        SpanningTree tree = run(algorithm, G).T;
        check((int)tree.edges.size() == numDrones(G) - 1, name + ", " + algorithm + ": sai so canh");
        check(same(tree.total_weight, correct), name + ", " + algorithm + ": sai tong trong so");
        DisjointSets V = makeSets(numDrones(G));
        for (const TreeEdge& e : tree.edges) check(joinSets(V, e.u, e.v), name + ", " + algorithm + ": co vong");
    }
}

void testAlgorithms() {
    compareAlgorithms(exampleGraph(), "vi du 6 drone");
    for (std::string formation : {"sphere", "helix", "grid3d", "multi_cluster", "random3d"}) {
        for (WeightModel model : {WeightModel::Euclidean, WeightModel::RFPathLoss, WeightModel::EnergyBattery}) {
            DroneGraph G = buildGraph(makeFormation(formation, 120), suggestedRange(formation, 120), model, 20);
            compareAlgorithms(G, formation + " " + nameOf(model));
        }
    }
    for (int i = 0; i < 10; i++) {
        compareAlgorithms(buildDenseGraph(makeFormation("random3d", 60, 100 + i), 0.4, 200 + i), "do thi day");
    }
    std::cout << "[PASS] 7 thuat toan cho cung ket qua tren 26 do thi\n";
}

// Prim chạy từng bước (để minh họa) phải cho đúng các cạnh, đúng thứ tự như MST_PRIM
void testPrimSteps() {
    for (std::string formation : {"sphere", "helix", "grid3d", "multi_cluster", "random3d"}) {
        DroneGraph G = buildGraph(makeFormation(formation, 200), suggestedRange(formation, 200));
        SpanningTree T = MST_PRIM(G, 0);
        PrimState S = startPrim(G, 0);
        size_t i = 0;
        while (S.Q.head != NIL) {
            PrimStep s = nextStep(G, S);
            if (s.parent == -1) continue;
            check(i < T.edges.size() && s.parent == T.edges[i].u && s.u == T.edges[i].v, "Prim tung buoc khac MST_PRIM");
            i++;
        }
        check(i == T.edges.size(), "Prim tung buoc thieu canh");
    }
    std::cout << "[PASS] Prim tung buoc giong het MST_PRIM\n";
}

// ----- 4. Các trường hợp biên -----
void testEdgeCases() {
    DroneGraph one = makeGraph({{0, 0, 0, 10}}, 10.0);
    check(MST_PRIM(one, 0).edges.empty(), "1 drone thi khong co canh nao");
    check(measure(MST_PRIM(one, 0), one).reached == 1, "1 drone thi dem duoc 1");

    // Hai cặp drone cách xa nhau, không liên lạc được
    DroneGraph two_pairs = makeGraph({{0, 0, 0, 10}, {1, 5, 0, 10}, {2, 500, 0, 10}, {3, 505, 0, 10}}, 10.0);
    addEdge(two_pairs, 0, 1);
    addEdge(two_pairs, 2, 3);
    SpanningTree a = MST_PRIM(two_pairs, 0);
    check(a.edges.size() == 1 && same(a.total_weight, 5), "Prim chi noi phan co drone chi huy");
    check(measure(a, two_pairs).reached == 2, "chi 2 drone nhan duoc lenh");
    SpanningTree b = MST_MERGEABLE_HEAP(two_pairs);
    check(b.edges.size() == 2 && same(b.total_weight, 10), "hop nhat dong canh phai cho rung gom 2 cay");

    // Hỏng 5 trong 200 drone
    DroneGraph G = buildGraph(makeFormation("sphere", 200), 26.0);
    std::vector<char> failed = markFailed(200, {5, 17, 42, 88, 120});
    RepairResult R = repairTree(G, MST_PRIM(G, 0), failed);
    SpanningTree recomputed = MST_PRIM(removeFailed(G, failed), 0);
    check(measure(R.T, G).reached == 195, "195 drone con song phai noi lai duoc het");
    check(same(R.T.total_weight, recomputed.total_weight), "cay khoi phuc phai toi uu");
    std::cout << "[PASS] Truong hop bien: 1 drone, do thi roi, drone hong\n";
}

// ----- 5. Bộ đếm và ví dụ 6 drone -----
void testCountersAndExample() {
    BinomialHeap H = MAKE_BINOMIAL_HEAP();
    op = OpCount();
    for (int i = 0; i < 1000; i++) BINOMIAL_HEAP_INSERT(H, newNode((i * 7919) % 1000, i));
    check(op.links == 994, "chen 1000 phan tu can dung 994 phep LINK");   // 1000 - số bit 1 của 1000
    check(op.comparisons == op.links, "moi phep LINK ung voi dung mot phep so sanh khoa");
    freeHeap(H);

    DroneGraph G = exampleGraph();
    check(G.num_edges == 11, "vi du 6 drone phai co 11 canh");
    check(std::fabs(MST_PRIM(G, 0).total_weight - 31.2094) < 1e-4, "vi du 6 drone phai co tong 31,2094");
    std::vector<int> order;
    PrimState S = startPrim(G, 0);
    while (S.Q.head != NIL) order.push_back(nextStep(G, S).u);
    check(order == std::vector<int>({0, 1, 4, 3, 2, 5}), "sai thu tu rut trong vi du 6 drone");
    std::cout << "[PASS] Bo dem va vi du 6 drone\n";
}

int main() {
    testRandomOperations(false, 1978);
    testRandomOperations(true, 2026);
    testUnion();
    testAlgorithms();
    testPrimSteps();
    testEdgeCases();
    testCountersAndExample();
    std::cout << "=== TAT CA DEU DAT ===\n";
    return 0;
}
