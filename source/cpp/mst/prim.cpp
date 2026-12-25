// THUẬT TOÁN PRIM - số ở cuối dòng là số dòng của mã giả trong slide 3.
//
// Bắt đầu từ r, mỗi bước kéo thêm vào cây T đỉnh "rẻ nhất" còn ở ngoài.
// Q chứa các đỉnh còn ở ngoài cây; key[v] = trọng số cạnh nhẹ nhất nối v với cây.

#include "prim.h"

#include <vector>

#include "binomial_heap.h"

SpanningTree MST_PRIM(const DroneGraph& G, int r) {
    int n = numDrones(G);
    SpanningTree T;
    std::vector<double> key(n);
    std::vector<int> pi(n, -1);                           // pi[v]: cha của v trong cây (-1 là NIL)
    std::vector<char> in_Q(n, true);                      // v còn trong Q không?
    std::vector<BinomialNode*> node_ptr(n);               // node_ptr[v]: nút của Q đang chứa v

    for (int u = 0; u < n; u++) key[u] = INF;             // 2, 3
    key[r] = 0;                                           // 4
    pi[r] = -1;                                           // 5

    BinomialHeap Q = MAKE_BINOMIAL_HEAP();                // 1   Q <- V[G]
    for (int u = 0; u < n; u++) {
        node_ptr[u] = newNode(key[u], u);
        BINOMIAL_HEAP_INSERT(Q, node_ptr[u]);
    }

    while (Q.head != NIL) {                               // 6
        BinomialNode* x = BINOMIAL_HEAP_EXTRACT_MIN(Q);   // 7
        int u = x->id;
        delete x;
        in_Q[u] = false;
        if (key[u] == INF) continue;                      // u không nối được với r: bỏ qua
        if (pi[u] != -1) addEdge(T, pi[u], u, key[u]);

        for (const Neighbor& e : G.adj[u]) {              // 8
            int v = e.to;
            double w = e.weight;                          // w(u, v)
            if (in_Q[v] && w < key[v]) {                  // 9
                pi[v] = u;                                // 10
                key[v] = w;                               // 11
                BINOMIAL_HEAP_DECREASE_KEY(Q, node_ptr[v], w, node_ptr);
            }
        }
    }
    return T;
}
