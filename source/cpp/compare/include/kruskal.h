#pragma once
// KRUSKAL: không dùng đống, chỉ để kiểm tra chéo kết quả của các thuật toán khác.

#include "drone_graph.h"
#include "spanning_tree.h"

SpanningTree kruskal(const DroneGraph& G);
