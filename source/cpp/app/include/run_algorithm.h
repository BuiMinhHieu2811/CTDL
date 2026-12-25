#pragma once
// CHẠY MỘT THUẬT TOÁN THEO TÊN, có đo thời gian và đếm số thao tác.
//
// Tên: prim_binomial, prim_binomial_cached, prim_binary, prim_fibonacci,
//      mst_mergeable_binomial, mst_mergeable_binary, kruskal

#include <string>

#include "drone_graph.h"
#include "op_count.h"
#include "spanning_tree.h"

struct RunResult {
    SpanningTree T;
    double ms = 0;       // thời gian chạy, mili giây
    OpCount count;       // số thao tác của đống
};

RunResult run(const std::string& algorithm, const DroneGraph& G);

double nowMs();          // đồng hồ, mili giây: thời gian chạy = nowMs() lúc sau - nowMs() lúc trước
