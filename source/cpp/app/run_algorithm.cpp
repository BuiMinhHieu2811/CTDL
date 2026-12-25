#include "run_algorithm.h"

#include <windows.h>

#include <stdexcept>

#include "kruskal.h"
#include "mergeable_binary.h"
#include "mergeable_mst.h"
#include "prim.h"
#include "prim_compare.h"

double nowMs() {
    LARGE_INTEGER now, frequency;
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&frequency);
    return now.QuadPart * 1000.0 / frequency.QuadPart;
}

static SpanningTree callByName(const std::string& algorithm, const DroneGraph& G) {
    if (algorithm == "prim_binomial") return MST_PRIM(G, G.root);
    if (algorithm == "prim_binomial_cached") return primMinCached(G, G.root);
    if (algorithm == "prim_binary") return primBinary(G, G.root);
    if (algorithm == "prim_fibonacci") return primFibonacci(G, G.root);
    if (algorithm == "mst_mergeable_binomial") return MST_MERGEABLE_HEAP(G);
    if (algorithm == "mst_mergeable_binary") return mergeableBinary(G);
    if (algorithm == "kruskal") return kruskal(G);
    throw std::invalid_argument("Khong co thuat toan: " + algorithm);
}

RunResult run(const std::string& algorithm, const DroneGraph& G) {
    RunResult R;
    op = OpCount();                      // đếm lại từ 0
    double start = nowMs();
    R.T = callByName(algorithm, G);
    R.ms = nowMs() - start;
    R.count = op;
    return R;
}
