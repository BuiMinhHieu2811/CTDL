#pragma once
// HỢP NHẤT NHIỀU ĐỐNG CẠNH: MST-MERGEABLE-HEAP (mục 2.2.3)
//
// Không cần drone chỉ huy. Ban đầu mỗi drone là một nhóm, nhóm i giữ các cạnh của mình
// trong đống E[i]. Mỗi bước: một nhóm lấy cạnh nhẹ nhất đi ra ngoài, nối với nhóm ở đầu kia,
// và hai đống cạnh được gộp bằng UNION. Đây là chỗ đống nhị thức có lợi thế: UNION chỉ O(lg n).

#include "drone_graph.h"
#include "spanning_tree.h"

// Heap là loại đống muốn dùng: mergeableMST<BinomialHeap>(g) hoặc mergeableMST<BinaryHeap>(g)
template <class Heap>
SpanningTree mergeableMST(const DroneGraph& g);
