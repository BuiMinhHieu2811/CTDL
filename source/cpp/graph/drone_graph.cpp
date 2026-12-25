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

DroneGraph::DroneGraph(const std::vector<Drone>& drones, double radio_range, WeightModel model, double beta)
    : drones(drones), adj(drones.size()), radio_range(radio_range), weight_model(model), beta(beta) {}

int DroneGraph::size() const { return (int)drones.size(); }

double DroneGraph::distance(int u, int v) const { return distanceBetween(drones[u], drones[v]); }

double DroneGraph::weight(int u, int v) const {
    double d = distance(u, v);
    if (weight_model == WeightModel::Euclidean) return d;
    if (weight_model == WeightModel::RFPathLoss) return d * d;

    // alpha * (d / R_max)^2 * 100  +  beta * (1/pin_u + 1/pin_v) * 10
    double ratio = d / radio_range;
    double battery_u = std::max(drones[u].battery, 0.15);   // pin dưới 15% coi như 15%
    double battery_v = std::max(drones[v].battery, 0.15);
    double alpha = 1.0 - beta;
    return alpha * (ratio * ratio) * 100.0 + beta * (1.0 / battery_u + 1.0 / battery_v) * 10.0;
}

void DroneGraph::addEdge(int u, int v) {
    double w = weight(u, v);
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
    num_edges++;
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
    DroneGraph g(drones, 11.0);
    for (int u = 0; u < g.size(); u++) {
        for (int v = u + 1; v < g.size(); v++) {
            if (g.distance(u, v) <= g.radio_range) g.addEdge(u, v);
        }
    }
    return g;
}
