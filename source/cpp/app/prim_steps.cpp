#include "prim_steps.h"

PrimState startPrim(const DroneGraph& G, int r) {
    int n = numDrones(G);
    PrimState S;
    S.key.assign(n, INF);
    S.pi.assign(n, -1);
    S.in_Q.assign(n, true);
    S.node_ptr.resize(n);
    S.key[r] = 0;
    for (int u = 0; u < n; u++) {
        S.node_ptr[u] = newNode(S.key[u], u);
        BINOMIAL_HEAP_INSERT(S.Q, S.node_ptr[u]);
    }
    return S;
}

PrimStep nextStep(const DroneGraph& G, PrimState& S) {
    BinomialNode* x = BINOMIAL_HEAP_EXTRACT_MIN(S.Q);
    int u = x->id;
    delete x;
    S.in_Q[u] = false;

    PrimStep s;
    s.u = u;
    s.parent = S.pi[u];
    s.weight = S.key[u];
    if (S.key[u] == INF) return s;        // u không nối được với r

    for (const Neighbor& e : G.adj[u]) {
        int v = e.to;
        double w = e.weight;
        if (S.in_Q[v] && w < S.key[v]) {
            S.pi[v] = u;
            S.key[v] = w;
            BINOMIAL_HEAP_DECREASE_KEY(S.Q, S.node_ptr[v], w, S.node_ptr);
            s.decreased.push_back(v);
        }
    }
    return s;
}
