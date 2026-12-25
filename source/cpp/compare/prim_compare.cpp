#include "prim_compare.h"

#include <vector>

#include "binary_heap.h"
#include "fibonacci_heap.h"
#include "min_cached_heap.h"

// ----- Đống nhị phân -----
SpanningTree primBinary(const DroneGraph& G, int r) {
    int n = numDrones(G);
    SpanningTree T;
    std::vector<double> key(n, INF);
    std::vector<int> pi(n, -1);
    std::vector<char> in_Q(n, true);
    key[r] = 0;

    BinaryHeap Q = makeBinaryHeap(n);
    for (int u = 0; u < n; u++) binaryInsert(Q, key[u], u);

    while (!Q.items.empty()) {
        int u = binaryExtractMin(Q).id;
        in_Q[u] = false;
        if (key[u] == INF) continue;
        if (pi[u] != -1) addEdge(T, pi[u], u, key[u]);

        for (const Neighbor& e : G.adj[u]) {
            int v = e.to;
            double w = e.weight;
            if (in_Q[v] && w < key[v]) {
                pi[v] = u;
                key[v] = w;
                binaryDecreaseKey(Q, v, w);
            }
        }
    }
    return T;
}

// ----- Đống Fibonacci -----
SpanningTree primFibonacci(const DroneGraph& G, int r) {
    int n = numDrones(G);
    SpanningTree T;
    std::vector<double> key(n, INF);
    std::vector<int> pi(n, -1);
    std::vector<char> in_Q(n, true);
    std::vector<FibonacciNode*> node_ptr(n);
    key[r] = 0;

    FibonacciHeap Q;
    for (int u = 0; u < n; u++) node_ptr[u] = fibonacciInsert(Q, key[u], u);

    while (Q.min != nullptr) {
        FibonacciNode* x = fibonacciExtractMin(Q);
        int u = x->id;
        delete x;
        in_Q[u] = false;
        if (key[u] == INF) continue;
        if (pi[u] != -1) addEdge(T, pi[u], u, key[u]);

        for (const Neighbor& e : G.adj[u]) {
            int v = e.to;
            double w = e.weight;
            if (in_Q[v] && w < key[v]) {
                pi[v] = u;
                key[v] = w;
                fibonacciDecreaseKey(Q, node_ptr[v], w);
            }
        }
    }
    return T;
}

// ----- Đống nhị thức lưu gốc nhỏ nhất -----
SpanningTree primMinCached(const DroneGraph& G, int r) {
    int n = numDrones(G);
    SpanningTree T;
    std::vector<double> key(n, INF);
    std::vector<int> pi(n, -1);
    std::vector<char> in_Q(n, true);
    std::vector<BinomialNode*> node_ptr(n);
    key[r] = 0;

    MinCachedHeap Q;
    for (int u = 0; u < n; u++) {
        node_ptr[u] = newNode(key[u], u);
        minCachedInsert(Q, node_ptr[u]);
    }

    while (Q.H.head != NIL) {
        BinomialNode* x = minCachedExtractMin(Q);
        int u = x->id;
        delete x;
        in_Q[u] = false;
        if (key[u] == INF) continue;
        if (pi[u] != -1) addEdge(T, pi[u], u, key[u]);

        for (const Neighbor& e : G.adj[u]) {
            int v = e.to;
            double w = e.weight;
            if (in_Q[v] && w < key[v]) {
                pi[v] = u;
                key[v] = w;
                minCachedDecreaseKey(Q, node_ptr[v], w, node_ptr);
            }
        }
    }
    return T;
}
