#include "json_output.h"

#include <iostream>

#include "binomial_heap.h"
#include "prim.h"

using std::cout;

// In một danh sách: [phần tử, phần tử, ...], mỗi phần tử in bằng hàm printOne
template <class List, class PrintOne>
static void printList(const List& list, PrintOne printOne) {
    cout << "[";
    bool first = true;
    for (const auto& item : list) {
        if (!first) cout << ",";
        first = false;
        printOne(item);
    }
    cout << "]";
}

static void printNumbers(const std::vector<int>& numbers) {
    printList(numbers, [](int x) { cout << x; });
}

void printDrones(const DroneGraph& g) {
    printList(g.drones, [](const Drone& d) {
        cout << "{\"id\":" << d.id << ",\"x\":" << d.x << ",\"y\":" << d.y << ",\"z\":" << d.z
             << ",\"battery\":" << d.battery << ",\"cluster\":" << d.cluster << "}";
    });
}

void printEdges(const std::vector<TreeEdge>& edges, const DroneGraph& g) {
    printList(edges, [&](const TreeEdge& e) {
        cout << "{\"u\":" << e.u << ",\"v\":" << e.v << ",\"w\":" << e.weight
             << ",\"d\":" << g.distance(e.u, e.v) << "}";
    });
}

// In cây nhị thức gốc x (đệ quy xuống các con)
static void printBinomialTree(const BinomialNode* x) {
    cout << "{\"id\":" << x->id << ",\"key\":";
    if (x->key == INF) cout << "\"inf\"";
    else cout << x->key;
    cout << ",\"degree\":" << x->degree << ",\"children\":[";
    for (const BinomialNode* c = x->child; c != nullptr; c = c->sibling) {
        if (c != x->child) cout << ",";
        printBinomialTree(c);
    }
    cout << "]}";
}

static void printForest(const BinomialHeap& Q) {
    cout << "[";
    for (const BinomialNode* root = Q.head; root != nullptr; root = root->sibling) {
        if (root != Q.head) cout << ",";
        printBinomialTree(root);
    }
    cout << "]";
}

void printTree(const DroneGraph& g, const SpanningTree& tree, const std::string& algorithm) {
    TreeMetrics m = measure(tree, g);
    cout << "\"algorithm\":\"" << algorithm << "\",\"num_vertices\":" << g.size()
         << ",\"num_edges\":" << g.num_edges << ",\"root_id\":" << g.root
         << ",\"radio_range\":" << g.radio_range << ",\"weight_model\":\"" << nameOf(g.weight_model)
         << "\",\"total_weight\":" << tree.total_weight << ",\"total_distance\":" << m.total_distance
         << ",\"max_hop_depth\":" << m.max_depth << ",\"max_degree\":" << m.max_degree
         << ",\"connected_vertices\":" << m.reached
         << ",\"is_connected\":" << (m.reached == g.size() ? "true" : "false")
         << ",\"elapsed_ms\":" << tree.ms;

    const OpCount& c = tree.count;
    cout << ",\n\"stats\":{\"inserts\":" << c.inserts << ",\"extract_mins\":" << c.extract_mins
         << ",\"decrease_keys\":" << c.decrease_keys << ",\"unions\":" << c.unions
         << ",\"links\":" << c.links << ",\"key_swaps\":" << c.key_swaps
         << ",\"comparisons\":" << c.comparisons << ",\"max_root_list_len\":" << c.max_roots << "}";

    cout << ",\n\"drones\":";
    printDrones(g);
    cout << ",\n\"mst_edges\":";
    printEdges(tree.edges, g);
}

// Vết từng bước của Prim, kèm hình dạng đống nhị thức sau mỗi bước
void printTrace(const DroneGraph& g) {
    std::vector<TreeEdge> all_edges;
    for (int u = 0; u < g.size(); u++) {
        for (const Neighbor& e : g.adj[u]) {
            if (u < e.to) all_edges.push_back({u, e.to, e.weight});
        }
    }
    cout << ",\n\"graph_edges\":";
    printEdges(all_edges, g);

    cout << ",\n\"trace\":[";
    primStepByStep(g, [&](const PrimStep& s, const BinomialHeap& Q) {
        if (s.step > 0) cout << ",";
        cout << "\n{\"step\":" << s.step << ",\"extracted_u\":" << s.u << ",\"parent_u\":" << s.parent
             << ",\"edge_weight\":" << (s.weight == INF ? -1.0 : s.weight)
             << ",\"heap_size\":" << g.size() - s.step << ",\"decreased\":";
        printNumbers(s.decreased);
        cout << ",\"forest\":";
        printForest(Q);
        cout << "}";
    });
    cout << "]";
}

void printRepair(const DroneGraph& g, const RepairResult& r, const std::vector<int>& failed) {
    cout << "\"total_drones\":" << g.size() << ",\"failed_count\":" << failed.size()
         << ",\"detached_components\":" << r.pieces << ",\"surviving_edges_kept\":" << r.kept_edges
         << ",\"new_bridge_edges_added\":" << r.new_edges.size()
         << ",\"local_repair_ms\":" << r.repaired.ms << ",\"full_recompute_ms\":" << r.recomputed.ms
         << ",\"local_repair_weight\":" << r.repaired.total_weight
         << ",\"full_recompute_weight\":" << r.recomputed.total_weight
         << ",\"recovered_vertices\":" << r.reconnected << ",\n\"failed_ids\":";
    printNumbers(failed);
    cout << ",\n\"drones\":";
    printDrones(g);
    cout << ",\n\"repaired_edges\":";
    printEdges(r.repaired.edges, g);
    cout << ",\n\"new_edges\":";
    printEdges(r.new_edges, g);
}
