#include "drone_graph.h"

#include <algorithm>
#include <cmath>

double distanceBetween(const Drone& a, const Drone& b) {
    double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
}

std::string nameOf(WeightModel m) {
    if (m == WeightModel::RFPathLoss) return "rf_pathloss";
    if (m == WeightModel::EnergyBattery) return "energy_battery";
    return "euclidean";
}

WeightModel weightModelFrom(const std::string& name) {
    if (name == "rf_pathloss") return WeightModel::RFPathLoss;
    if (name == "energy_battery") return WeightModel::EnergyBattery;
    return WeightModel::Euclidean;
}

DroneGraph makeGraph(const std::vector<Drone>& drones, double radio_range, WeightModel model, double beta) {
    DroneGraph G;
    G.drones = drones;
    G.adj.resize(drones.size());
    G.radio_range = radio_range;
    G.weight_model = model;
    G.beta = beta;
    return G;
}

int numDrones(const DroneGraph& G) { return G.drones.size(); }

double distanceBetween(const DroneGraph& G, int u, int v) {
    return distanceBetween(G.drones[u], G.drones[v]);
}

double edgeWeight(const DroneGraph& G, int u, int v) {
    double d = distanceBetween(G, u, v);
    if (G.weight_model == WeightModel::Euclidean) return d;
    if (G.weight_model == WeightModel::RFPathLoss) return d * d;

    // alpha * (d / R_max)^2 * 100  +  beta * (1/pin_u + 1/pin_v) * 10
    double ratio = d / G.radio_range;
    double battery_u = std::max(G.drones[u].battery, 0.15);   // pin dưới 15% coi như 15%
    double battery_v = std::max(G.drones[v].battery, 0.15);
    double alpha = 1.0 - G.beta;
    return alpha * (ratio * ratio) * 100.0 + G.beta * (1.0 / battery_u + 1.0 / battery_v) * 10.0;
}

void addEdge(DroneGraph& G, int u, int v) {
    double w = edgeWeight(G, u, v);
    G.adj[u].push_back({v, w});
    G.adj[v].push_back({u, w});
    G.num_edges++;
}

DroneGraph exampleGraph() {
    std::vector<Drone> drones = {
        // mã   x   y   z    pin
        {0,     0,  0, 10,  1.00},
        {1,     6,  0, 10,  0.92},
        {2,     0,  8, 10,  0.85},
        {3,     6,  8, 10,  0.78},
        {4,    10,  4, 13,  0.65},
        {5,     3, 12, 14,  0.90},
    };
    DroneGraph G = makeGraph(drones, 11.0);
    for (int u = 0; u < numDrones(G); u++) {
        for (int v = u + 1; v < numDrones(G); v++) {
            if (distanceBetween(G, u, v) <= G.radio_range) addEdge(G, u, v);
        }
    }
    return G;
}
