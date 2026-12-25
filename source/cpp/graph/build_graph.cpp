#include "build_graph.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <random>
#include <tuple>
#include <unordered_map>
#include <utility>

#include "disjoint_sets.h"

// Nếu đồ thị bị tách thành nhiều mảnh: lần lượt nối một mảnh với mảnh gần nó nhất
static void connectComponents(DroneGraph& G, DisjointSets& sets) {
    while (sets.count > 1) {
        std::unordered_map<int, std::vector<int>> parts;
        for (int i = 0; i < numDrones(G); i++) parts[findSet(sets, i)].push_back(i);

        // Mỗi mảnh chỉ xét khoảng 64 drone mẫu cho nhanh
        const std::vector<int>& first = parts.begin()->second;
        size_t step_first = std::max<size_t>(1, first.size() / 64);
        double best = INFINITY;
        int best_u = -1, best_v = -1;
        for (auto it = std::next(parts.begin()); it != parts.end(); ++it) {
            const std::vector<int>& other = it->second;
            size_t step_other = std::max<size_t>(1, other.size() / 64);
            for (size_t i = 0; i < first.size(); i += step_first) {
                for (size_t j = 0; j < other.size(); j += step_other) {
                    double d = distanceBetween(G, first[i], other[j]);
                    if (d < best) {
                        best = d;
                        best_u = first[i];
                        best_v = other[j];
                    }
                }
            }
        }
        addEdge(G, best_u, best_v);
        joinSets(sets, best_u, best_v);
    }
}

// Nối các cặp drone cách nhau không quá R_max.
// Chia không gian thành các ô cạnh R_max: láng giềng của một drone chỉ có thể nằm trong
// ô của nó hoặc 26 ô xung quanh, nên không phải xét tất cả n^2 cặp.
DroneGraph buildGraph(const std::vector<Drone>& drones, double radio_range, WeightModel model,
                      int max_neighbors, double beta) {
    DroneGraph G = makeGraph(drones, radio_range, model, beta);
    DisjointSets sets = makeSets(numDrones(G));

    using Cell = std::tuple<int, int, int>;
    std::map<Cell, std::vector<int>> drones_in_cell;
    auto cellIndex = [&](double coordinate) { return (int)std::floor(coordinate / radio_range); };
    for (const Drone& d : drones) {
        drones_in_cell[Cell(cellIndex(d.x), cellIndex(d.y), cellIndex(d.z))].push_back(d.id);
    }

    for (int u = 0; u < numDrones(G); u++) {
        // Tìm các drone v > u nằm trong tầm sóng (v > u để mỗi cạnh chỉ xét một lần)
        std::vector<std::pair<double, int>> nearby;
        const Drone& d = drones[u];
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                for (int dz = -1; dz <= 1; dz++) {
                    auto cell = drones_in_cell.find(
                        Cell(cellIndex(d.x) + dx, cellIndex(d.y) + dy, cellIndex(d.z) + dz));
                    if (cell == drones_in_cell.end()) continue;
                    for (int v : cell->second) {
                        double dist = distanceBetween(G, u, v);
                        if (v > u && dist <= radio_range) nearby.push_back({dist, v});
                    }
                }
            }
        }

        // Vùng quá đông: chỉ giữ lại các láng giềng gần nhất
        if ((int)nearby.size() > max_neighbors) {
            std::nth_element(nearby.begin(), nearby.begin() + max_neighbors, nearby.end());
            nearby.resize(max_neighbors);
        }
        for (const auto& pair : nearby) {
            addEdge(G, u, pair.second);
            joinSets(sets, u, pair.second);
        }
    }

    connectComponents(G, sets);
    return G;
}

// Đồ thị ngẫu nhiên với mật độ cho trước (Thí nghiệm 2), không giới hạn tầm sóng
DroneGraph buildDenseGraph(const std::vector<Drone>& drones, double density, unsigned seed) {
    DroneGraph G = makeGraph(drones, 1000.0);
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> random01(0.0, 1.0);

    // Nối thành một chuỗi 0-1-2-... trước để chắc chắn liên thông
    for (int i = 1; i < numDrones(G); i++) addEdge(G, i - 1, i);

    for (int u = 0; u < numDrones(G); u++) {
        for (int v = u + 2; v < numDrones(G); v++) {
            if (random01(rng) <= density) addEdge(G, u, v);
        }
    }
    return G;
}
