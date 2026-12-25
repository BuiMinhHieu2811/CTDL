#include "algorithms.h"

#include <stdexcept>

#include "binary_heap.h"
#include "binomial_heap.h"
#include "fibonacci_heap.h"
#include "min_cached_heap.h"
#include "kruskal.h"
#include "mergeable_mst.h"
#include "prim.h"

SpanningTree run(const std::string& algorithm, const DroneGraph& g) {
    if (algorithm == "prim_binomial") return prim<BinomialHeap>(g);
    if (algorithm == "prim_binomial_cached") return prim<MinCachedBinomialHeap>(g);
    if (algorithm == "prim_binary") return prim<BinaryHeap>(g);
    if (algorithm == "prim_fibonacci") return prim<FibonacciHeap>(g);
    if (algorithm == "mst_mergeable_binomial") return mergeableMST<BinomialHeap>(g);
    if (algorithm == "mst_mergeable_binary") return mergeableMST<BinaryHeap>(g);
    if (algorithm == "kruskal") return kruskal(g);
    throw std::invalid_argument("Khong co thuat toan: " + algorithm);
}
