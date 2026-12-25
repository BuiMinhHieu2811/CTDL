#include "json_output.h"

#include <iostream>

#include "binomial_heap.h"
#include "prim_steps.h"

using std::cout;

// ----- Các danh sách: [phần tử, phần tử, ...] -----

void printNumbers(const std::vector<int>& numbers) {
    cout << "[";
    for (size_t i = 0; i < numbers.size(); i++) {
        if (i > 0) cout << ",";
        cout << numbers[i];
    }
    cout << "]";
}

void printDrones(const DroneGraph& G) {
    cout << "[";
    for (int i = 0; i < numDrones(G); i++) {
        const Drone& d = G.drones[i];
        if (i > 0) cout << ",";
        cout << "{\"id\":" << d.id << ",\"x\":" << d.x << ",\"y\":" << d.y << ",\"z\":" << d.z
             << ",\"battery\":" << d.battery << ",\"cluster\":" << d.cluster << "}";
    }
    cout << "]";
}

void printEdges(const std::vector<TreeEdge>& edges, const DroneGraph& G) {
    cout << "[";
    for (size_t i = 0; i < edges.size(); i++) {
        const TreeEdge& e = edges[i];
        if (i > 0) cout << ",";
        cout << "{\"u\":" << e.u << ",\"v\":" << e.v << ",\"w\":" << e.weight
             << ",\"d\":" << distanceBetween(G, e.u, e.v) << "}";
    }
    cout << "]";
}

// In cây nhị thức gốc x (đệ quy xuống các con)
static void printBinomialTree(const BinomialNode* x) {
    cout << "{\"id\":" << x->id << ",\"key\":";
    if (x->key == INF) cout << "\"inf\"";
    else cout << x->key;
    cout << ",\"degree\":" << x->degree << ",\"children\":[";
    for (const BinomialNode* c = x->child; c != NIL; c = c->sibling) {
        if (c != x->child) cout << ",";
        printBinomialTree(c);
    }
    cout << "]}";
}

static void printForest(const BinomialHeap& H) {
    cout << "[";
    for (const BinomialNode* x = H.head; x != NIL; x = x->sibling) {
        if (x != H.head) cout << ",";
        printBinomialTree(x);
    }
    cout << "]";
}

// ----- Kết quả của một thuật toán -----

void printResult(const DroneGraph& G, const RunResult& R, const std::string& algorithm) {
    TreeMetrics m = measure(R.T, G);
    cout << "\"algorithm\":\"" << algorithm << "\",\"num_vertices\":" << numDrones(G)
         << ",\"num_edges\":" << G.num_edges << ",\"root_id\":" << G.root
         << ",\"radio_range\":" << G.radio_range << ",\"weight_model\":\"" << nameOf(G.weight_model)
         << "\",\"total_weight\":" << R.T.total_weight << ",\"total_distance\":" << m.total_distance
         << ",\"max_hop_depth\":" << m.max_depth << ",\"max_degree\":" << m.max_degree
         << ",\"connected_vertices\":" << m.reached
         << ",\"is_connected\":" << (m.reached == numDrones(G) ? "true" : "false")
         << ",\"elapsed_ms\":" << R.ms;

    const OpCount& c = R.count;
    cout << ",\n\"stats\":{\"inserts\":" << c.inserts << ",\"extract_mins\":" << c.extract_mins
         << ",\"decrease_keys\":" << c.decrease_keys << ",\"unions\":" << c.unions
         << ",\"links\":" << c.links << ",\"key_swaps\":" << c.key_swaps
         << ",\"comparisons\":" << c.comparisons << "}";

    cout << ",\n\"drones\":";
    printDrones(G);
    cout << ",\n\"mst_edges\":";
    printEdges(R.T.edges, G);
}

// ----- Vết từng bước của Prim -----

static void printStep(int number, const PrimStep& s, const PrimState& S, int heap_size) {
    if (number > 0) cout << ",";
    cout << "\n{\"step\":" << number << ",\"extracted_u\":" << s.u << ",\"parent_u\":" << s.parent
         << ",\"edge_weight\":" << (s.weight == INF ? -1.0 : s.weight)
         << ",\"heap_size\":" << heap_size << ",\"decreased\":";
    printNumbers(s.decreased);
    cout << ",\"forest\":";
    printForest(S.Q);
    cout << "}";
}

void printTrace(const DroneGraph& G) {
    std::vector<TreeEdge> all_edges;
    for (int u = 0; u < numDrones(G); u++) {
        for (const Neighbor& e : G.adj[u]) {
            if (u < e.to) all_edges.push_back({u, e.to, e.weight});
        }
    }
    cout << ",\n\"graph_edges\":";
    printEdges(all_edges, G);

    cout << ",\n\"trace\":[";
    PrimState S = startPrim(G, G.root);
    int number = 0;
    printStep(number, PrimStep(), S, numDrones(G));       // bước 0: vừa khởi tạo
    while (S.Q.head != NIL) {
        PrimStep s = nextStep(G, S);
        number++;
        printStep(number, s, S, numDrones(G) - number);
    }
    cout << "]";
}
