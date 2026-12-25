// Thuật toán giống hệt MST_MERGEABLE_HEAP trong mst/mergeable_mst.cpp, chỉ khác các hàm của đống.

#include "mergeable_binary.h"

#include <queue>
#include <utility>
#include <vector>

#include "binary_heap.h"
#include "disjoint_sets.h"

SpanningTree mergeableBinary(const DroneGraph& G) {
    int n = numDrones(G);
    SpanningTree T;
    DisjointSets V = makeSets(n);
    std::vector<BinaryHeap> E(n);
    std::vector<TreeEdge> edge;
    std::queue<int> waiting;

    for (int i = 0; i < n; i++) {
        for (const Neighbor& e : G.adj[i]) {
            binaryInsert(E[i], e.weight, edge.size());
            edge.push_back({i, e.to, e.weight});
        }
        waiting.push(i);
    }

    while (V.count > 1 && !waiting.empty()) {
        int i = waiting.front();
        if (findSet(V, i) != i || E[i].items.empty()) {
            waiting.pop();
            continue;
        }
        TreeEdge e = edge[binaryExtractMin(E[i]).id];
        int j = findSet(V, e.v);
        if (i != j) {
            addEdge(T, e.u, e.v, e.weight);
            waiting.pop();
            if (uniteSets(V, i, j) == j) std::swap(i, j);
            binaryUnion(E[i], E[j]);
            waiting.push(i);
        }
    }
    return T;
}
