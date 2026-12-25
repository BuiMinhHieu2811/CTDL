#pragma once
// ĐỒ THỊ ĐÀN DRONE: mỗi đỉnh là một drone, mỗi cạnh là một cặp drone liên lạc được với nhau.

#include <string>
#include <vector>

struct Drone {
    int id = 0;
    double x = 0, y = 0, z = 0;   // tọa độ (mét)
    double battery = 1.0;         // mức pin: 1.0 = 100%
    int cluster = 0;              // thuộc nhóm cất cánh nào
};

double distanceBetween(const Drone& a, const Drone& b);   // khoảng cách Euclid (mét)

// Ba cách tính trọng số cạnh (mục 1.2)
enum class WeightModel {
    Euclidean,       // d
    RFPathLoss,      // d^2
    EnergyBattery    // khoảng cách kết hợp mức pin (Phần IV)
};

std::string nameOf(WeightModel m);
WeightModel weightModelFrom(const std::string& name);

struct Neighbor {
    int to;          // drone ở đầu bên kia
    double weight;   // trọng số cạnh
};

struct DroneGraph {
    std::vector<Drone> drones;
    std::vector<std::vector<Neighbor>> adj;   // adj[u] = danh sách láng giềng của u
    int num_edges = 0;
    int root = 0;                             // drone chỉ huy
    double radio_range = 30.0;                // R_max
    WeightModel weight_model = WeightModel::Euclidean;
    double beta = 0.3;                        // hệ số phần pin; hệ số phần khoảng cách alpha = 1 - beta
};

// Đồ thị gồm các drone đã cho, chưa có cạnh nào
DroneGraph makeGraph(const std::vector<Drone>& drones, double radio_range,
                     WeightModel model = WeightModel::Euclidean, double beta = 0.3);

int numDrones(const DroneGraph& G);
double distanceBetween(const DroneGraph& G, int u, int v);   // khoảng cách giữa drone u và drone v
double edgeWeight(const DroneGraph& G, int u, int v);        // w(u, v), tính theo weight_model
void addEdge(DroneGraph& G, int u, int v);                   // nối u với v

// Ví dụ 6 drone trong mục 1.5: nối mọi cặp cách nhau không quá 11 m, được 11 cạnh
DroneGraph exampleGraph();
