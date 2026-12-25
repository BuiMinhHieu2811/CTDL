#pragma once
// Xuất kết quả dạng JSON để giao diện Python (app.py) đọc.

#include <string>
#include <vector>

#include "drone_graph.h"
#include "run_algorithm.h"
#include "spanning_tree.h"

void printNumbers(const std::vector<int>& numbers);
void printDrones(const DroneGraph& G);
void printEdges(const std::vector<TreeEdge>& edges, const DroneGraph& G);

void printResult(const DroneGraph& G, const RunResult& R, const std::string& algorithm);
void printTrace(const DroneGraph& G);   // vết từng bước của Prim, kèm hình dạng đống nhị thức
