#pragma once
// SINH DỮ LIỆU: tọa độ và mức pin cho 5 đội hình biểu diễn.
// Cùng một seed luôn cho cùng một đàn drone, nên thí nghiệm lặp lại được.

#include <string>
#include <vector>

#include "drone_graph.h"

// formation: "sphere", "helix", "grid3d", "multi_cluster" hoặc "random3d"
std::vector<Drone> makeFormation(const std::string& formation, int n, unsigned seed = 42, int num_clusters = 4);

// Tầm sóng R_max cho từng đội hình, chọn để mỗi drone có khoảng 10-16 láng giềng
double suggestedRange(const std::string& formation, int n);
