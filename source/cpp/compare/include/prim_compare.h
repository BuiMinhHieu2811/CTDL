#pragma once
// PRIM VỚI CÁC LOẠI ĐỐNG KHÁC, để so sánh thời gian với MST_PRIM.
// Thuật toán giống hệt MST_PRIM trong mst/prim.cpp, chỉ khác các hàm của đống.

#include "drone_graph.h"
#include "spanning_tree.h"

SpanningTree primBinary(const DroneGraph& G, int r);       // đống nhị phân
SpanningTree primFibonacci(const DroneGraph& G, int r);    // đống Fibonacci
SpanningTree primMinCached(const DroneGraph& G, int r);    // đống nhị thức lưu gốc nhỏ nhất
