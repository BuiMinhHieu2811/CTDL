#pragma once
// THUẬT TOÁN CHÍNH: PRIM (mục 2.2.2)

#include <functional>
#include <vector>

#include "drone_graph.h"
#include "binomial_heap.h"
#include "spanning_tree.h"

// Heap là loại đống muốn dùng: prim<BinomialHeap>(g), prim<BinaryHeap>(g), prim<FibonacciHeap>(g)
template <class Heap>
SpanningTree prim(const DroneGraph& g);

// Bản chạy từng bước, để minh họa: cùng thuật toán trên, sau mỗi bước gọi onStep(bước, Q)

struct PrimStep {
    int step = 0;
    int u = -1;                    // drone vừa rút ra
    int parent = -1;               // drone truyền lệnh cho u
    double weight = 0;             // trọng số cạnh vừa thêm
    std::vector<int> decreased;    // các drone vừa được giảm khóa
};

void primStepByStep(const DroneGraph& g,
                    std::function<void(const PrimStep& step, const BinomialHeap& Q)> onStep);
