// MST-MERGEABLE-HEAP - số ở cuối dòng là số dòng của mã giả trong slide.
//
// Ban đầu mỗi đỉnh là một tập V[i], có đống E[i] chứa các cạnh đi ra từ nó.
// Mỗi bước: một tập lấy cạnh nhẹ nhất đi ra ngoài, rồi gộp với tập ở đầu kia, gộp luôn hai đống cạnh.

#include "mergeable_mst.h"

#include <queue>
#include <utility>
#include <vector>

#include "binomial_heap.h"
#include "disjoint_sets.h"

SpanningTree MST_MERGEABLE_HEAP(const DroneGraph& G) {
    int n = numDrones(G);
    SpanningTree T;                                               // 1
    DisjointSets V = makeSets(n);                                 // 2, 3
    std::vector<BinomialHeap> E(n);
    std::vector<TreeEdge> edge;                                   // nút của đống chỉ lưu số thứ tự cạnh
    std::queue<int> waiting;                                      // các tập chờ tới lượt (để chọn ở dòng 8)

    for (int i = 0; i < n; i++) {                                 // 2
        E[i] = MAKE_BINOMIAL_HEAP();                              // 4
        for (const Neighbor& e : G.adj[i]) {                      // 5
            BINOMIAL_HEAP_INSERT(E[i], newNode(e.weight, edge.size()));
            edge.push_back({i, e.to, e.weight});
        }
        waiting.push(i);
    }

    while (V.count > 1 && !waiting.empty()) {                     // 7
        int i = waiting.front();                                  // 8
        if (findSet(V, i) != i || E[i].head == NIL) {             //    V[i] đã bị hủy, hoặc hết cạnh: chọn tập khác
            waiting.pop();
            continue;
        }
        BinomialNode* x = BINOMIAL_HEAP_EXTRACT_MIN(E[i]);        // 9
        TreeEdge e = edge[x->id];                                 //    cạnh (u, v)
        delete x;
        int j = findSet(V, e.v);                                  // 10  u thuộc V[i], v thuộc V[j]
        if (i != j) {                                             // 11
            addEdge(T, e.u, e.v, e.weight);                       // 12
            waiting.pop();
            if (uniteSets(V, i, j) == j) std::swap(i, j);         // 13  gọi tập mới là V[i], tập bị hủy là V[j]
            E[i] = BINOMIAL_HEAP_UNION(E[i], E[j]);               // 14
            waiting.push(i);
        }
    }

    for (BinomialHeap& H : E) freeHeap(H);                        // các cạnh thừa không dùng tới
    return T;
}
