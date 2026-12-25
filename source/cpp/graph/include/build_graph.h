#pragma once
// DỰNG ĐỒ THỊ từ tọa độ các drone.

#include <vector>

#include "drone_graph.h"

// Nối các cặp drone cách nhau không quá R_max; mỗi drone giữ tối đa max_neighbors láng giềng gần nhất.
// Nếu đồ thị bị tách thành nhiều mảnh thì tự thêm cạnh nối các mảnh lại.
DroneGraph buildGraph(const std::vector<Drone>& drones, double radio_range,
                      WeightModel model = WeightModel::Euclidean, int max_neighbors = 24, double beta = 0.3);

// Đồ thị ngẫu nhiên với mật độ cho trước (Thí nghiệm 2), không giới hạn tầm sóng
DroneGraph buildDenseGraph(const std::vector<Drone>& drones, double density, unsigned seed);
