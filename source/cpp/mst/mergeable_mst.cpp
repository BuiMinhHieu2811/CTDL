#include "mergeable_mst.h"

#include <queue>
#include <vector>

#include "binary_heap.h"
#include "binomial_heap.h"
#include "disjoint_set.h"
#include "timer.h"

template <class Heap>
SpanningTree mergeableMST(const DroneGraph& g) {
    Timer timer;
    SpanningTree tree;
    int n = g.size();

    DisjointSet groups(n);
    std::vector<Heap> E(n);               // E[i] = đống các cạnh của nhóm i
    std::vector<TreeEdge> edge;           // đống chỉ lưu số thứ tự; edge[id] là cạnh thật
    edge.reserve(2 * g.num_edges);
    std::queue<int> waiting;              // các nhóm chờ tới lượt

    for (int u = 0; u < n; u++) {
        for (const Neighbor& e : g.adj[u]) {
            E[u].insert(e.weight, (int)edge.size());
            edge.push_back({u, e.to, e.weight});
        }
        waiting.push(u);
    }

    while (groups.count() > 1 && !waiting.empty()) {
        int i = waiting.front();
        waiting.pop();
        if (groups.find(i) != i) continue;            // nhóm i đã bị gộp vào nhóm khác

        while (!E[i].empty()) {
            TreeEdge e = edge[E[i].extractMin().id];
            int a = groups.find(e.u);
            int b = groups.find(e.v);
            if (a == b) continue;                     // cạnh nội bộ trong nhóm: bỏ qua

            tree.add(e.u, e.v, e.weight);
            groups.unite(a, b);
            int kept = groups.find(a);                // nhóm còn lại sau khi gộp
            int absorbed = (kept == a) ? b : a;       // nhóm bị gộp
            E[kept].unite(E[absorbed]);               // <- phép UNION
            waiting.push(kept);
            break;
        }
    }

    tree.ms = timer.ms();
    for (const Heap& heap : E) tree.count.add(heap.count);
    return tree;
}

// Tạo sẵn hàm mergeableMST cho hai loại đống
template SpanningTree mergeableMST<BinomialHeap>(const DroneGraph& g);
template SpanningTree mergeableMST<BinaryHeap>(const DroneGraph& g);
