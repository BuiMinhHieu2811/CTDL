#pragma once
// Chọn thuật toán theo tên: prim_binomial, prim_binomial_cached, prim_binary, prim_fibonacci,
// mst_mergeable_binomial, mst_mergeable_binary, kruskal

#include <string>

#include "drone_graph.h"
#include "spanning_tree.h"

SpanningTree run(const std::string& algorithm, const DroneGraph& g);
