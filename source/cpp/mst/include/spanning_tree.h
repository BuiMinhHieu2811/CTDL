#pragma once
// KẾT QUẢ: cây khung T và các chỉ số đánh giá cây.

#include <vector>

#include "drone_graph.h"

struct TreeEdge {
    int u, v;
    double weight;
};

struct SpanningTree {
    std::vector<TreeEdge> edges;
    double total_weight = 0;
};

void addEdge(SpanningTree& T, int u, int v, double weight);    // T <- T hợp {(u, v)}

struct TreeMetrics {
    double total_distance = 0;    // tổng chiều dài các liên kết (mét)
    std::vector<int> degree;      // degree[v] = số kết nối của drone v
    int max_degree = 0;
    int max_depth = 0;            // số chặng xa nhất tính từ drone chỉ huy
    int reached = 0;              // số drone nhận được lệnh từ drone chỉ huy
};

TreeMetrics measure(const SpanningTree& T, const DroneGraph& G);
