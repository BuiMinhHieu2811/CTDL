#pragma once
// Xuất kết quả dạng JSON để giao diện Python (app.py) đọc.

#include <string>
#include <vector>

#include "drone_graph.h"
#include "repair.h"
#include "spanning_tree.h"

void printDrones(const DroneGraph& g);
void printEdges(const std::vector<TreeEdge>& edges, const DroneGraph& g);

void printTree(const DroneGraph& g, const SpanningTree& tree, const std::string& algorithm);
void printTrace(const DroneGraph& g);   // vết từng bước của Prim, kèm hình dạng đống nhị thức
void printRepair(const DroneGraph& g, const RepairResult& r, const std::vector<int>& failed);
