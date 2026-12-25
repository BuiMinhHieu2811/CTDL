#pragma once
// PRIM CHẠY TỪNG BƯỚC, để minh họa. Cùng thuật toán với MST_PRIM, nhưng dừng lại sau mỗi lần rút
// một đỉnh để in ra được hình dạng của đống Q lúc đó.
//
//     PrimState S = startPrim(G, r);
//     while (S.Q.head != NIL) {
//         PrimStep s = nextStep(G, S);
//         ... in s và S.Q ...
//     }
//     // Bước cuối làm Q rỗng nên không cần freeHeap

#include <vector>

#include "binomial_heap.h"
#include "drone_graph.h"

struct PrimState {                        // các biến của MST_PRIM
    BinomialHeap Q;
    std::vector<double> key;
    std::vector<int> pi;
    std::vector<char> in_Q;
    std::vector<BinomialNode*> node_ptr;
};

struct PrimStep {                         // chuyện gì xảy ra trong một bước
    int u = -1;                           // drone vừa rút ra
    int parent = -1;                      // drone truyền lệnh cho u (-1: không có)
    double weight = 0;                    // trọng số cạnh vừa thêm
    std::vector<int> decreased;           // các drone vừa được giảm khóa
};

PrimState startPrim(const DroneGraph& G, int r);          // dòng 1-5: đưa mọi đỉnh vào Q
PrimStep nextStep(const DroneGraph& G, PrimState& S);     // dòng 7-11: một vòng lặp while
