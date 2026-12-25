// THUẬT TOÁN PRIM
//
// Bắt đầu từ drone chỉ huy, mỗi bước kéo thêm vào cây drone "rẻ nhất" còn ở ngoài.
// Đống Q chứa các drone còn ở ngoài, với key[v] = trọng số cạnh nhẹ nhất nối v vào cây.

#include "prim.h"

#include "binary_heap.h"
#include "fibonacci_heap.h"
#include "min_cached_heap.h"
#include "timer.h"

template <class Heap>
SpanningTree prim(const DroneGraph& g) {
    Timer timer;
    SpanningTree tree;
    int n = g.size();

    std::vector<double> key(n, INF);        // ban đầu chưa drone nào có đường vào cây
    std::vector<int> parent(n, -1);         // parent[v] = drone truyền lệnh cho v (-1 là NIL)
    std::vector<char> in_tree(n, false);    // không dùng vector<bool> vì nó nén bit, đọc chậm
    key[g.root] = 0;                        // để drone chỉ huy được rút ra đầu tiên

    Heap Q(n);
    for (int v = 0; v < n; v++) Q.insert(key[v], v);

    while (!Q.empty()) {
        Item min = Q.extractMin();
        int u = min.id;
        in_tree[u] = true;
        if (parent[u] != -1) tree.add(parent[u], u, min.key);

        if (min.key == INF) continue;       // u nằm ngoài tầm với của cây

        // u vừa vào cây: các láng giềng của u có thể có đường nối rẻ hơn qua u
        for (const Neighbor& e : g.adj[u]) {
            int v = e.to;
            if (!in_tree[v] && e.weight < key[v]) {
                key[v] = e.weight;
                parent[v] = u;
                Q.decreaseKey(v, e.weight);
            }
        }
    }

    tree.ms = timer.ms();
    tree.count = Q.count;
    return tree;
}

// Tạo sẵn hàm prim cho từng loại đống
template SpanningTree prim<BinomialHeap>(const DroneGraph& g);
template SpanningTree prim<MinCachedBinomialHeap>(const DroneGraph& g);
template SpanningTree prim<BinaryHeap>(const DroneGraph& g);
template SpanningTree prim<FibonacciHeap>(const DroneGraph& g);

// Cùng thuật toán trên, nhưng sau mỗi bước gọi onStep để in ra màn hình
void primStepByStep(const DroneGraph& g,
                    std::function<void(const PrimStep& step, const BinomialHeap& Q)> onStep) {
    std::vector<double> key(g.size(), INF);
    std::vector<int> parent(g.size(), -1);
    std::vector<bool> in_tree(g.size(), false);
    key[g.root] = 0;

    BinomialHeap Q(g.size());
    for (int v = 0; v < g.size(); v++) Q.insert(key[v], v);
    PrimStep s;
    onStep(s, Q);                  // bước 0: vừa khởi tạo

    while (!Q.empty()) {
        Item min = Q.extractMin();
        int u = min.id;
        in_tree[u] = true;

        s.step++;
        s.u = u;
        s.parent = parent[u];
        s.weight = min.key;
        s.decreased.clear();
        for (const Neighbor& e : g.adj[u]) {
            if (min.key < INF && !in_tree[e.to] && e.weight < key[e.to]) {
                key[e.to] = e.weight;
                parent[e.to] = u;
                Q.decreaseKey(e.to, e.weight);
                s.decreased.push_back(e.to);
            }
        }
        onStep(s, Q);
    }
}
