#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <limits>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../core/dsu.hpp"

namespace drone_mst {

static const double kPi = 3.14159265358979323846;

struct Drone {
    int id = 0;
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double battery = 1.0;  // [0.2, 1.0]
    int cluster_id = 0;    // cum/tieu doi drone
};

struct Edge {
    int to = 0;
    double weight = 0.0;
    double distance = 0.0;
};

struct UndirectedEdge {
    int u = 0;
    int v = 0;
    double weight = 0.0;
    double distance = 0.0;
};

enum class WeightModel {
    Euclidean = 0,     // w(u,v) = d(u,v)
    RFPathLoss = 1,    // w(u,v) = d(u,v)^2 (Friis free-space path loss)
    EnergyBattery = 2  // w(u,v) = alpha*(d/R)^gamma + beta*(1/b_u + 1/b_v)
};

inline WeightModel parse_weight_model(const std::string& name) {
    if (name == "rf" || name == "rf_pathloss" || name == "d2") return WeightModel::RFPathLoss;
    if (name == "energy" || name == "energy_battery" || name == "battery") return WeightModel::EnergyBattery;
    return WeightModel::Euclidean;
}

inline std::string weight_model_name(WeightModel m) {
    switch (m) {
        case WeightModel::RFPathLoss: return "rf_pathloss";
        case WeightModel::EnergyBattery: return "energy_battery";
        default: return "euclidean";
    }
}

struct DroneGraph {
    std::vector<Drone> drones;
    std::vector<std::vector<Edge>> adj;
    int root_id = 0;
    double radio_range = 30.0;
    WeightModel weight_model = WeightModel::Euclidean;
    double beta = 0.3;     // trong so thanh phan pin (alpha = 1 - beta)
    size_t num_edges = 0;  // so canh vo huong |E|

    int num_vertices() const { return static_cast<int>(drones.size()); }

    void reset_edges() {
        adj.assign(drones.size(), std::vector<Edge>());
        num_edges = 0;
    }

    static double euclidean_dist(const Drone& a, const Drone& b) {
        double dx = a.x - b.x;
        double dy = a.y - b.y;
        double dz = a.z - b.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

    double compute_weight(int u, int v, double dist) const {
        if (weight_model == WeightModel::Euclidean) {
            return dist;
        }
        if (weight_model == WeightModel::RFPathLoss) {
            return dist * dist;
        }
        // Energy & Battery-Aware RF Model (Phan IV):
        // alpha * (d / R_scale)^2 + beta * (1/b_u + 1/b_v)
        double r_scale = std::max(radio_range, 1.0);
        double norm_d = dist / r_scale;
        double bu = std::max(drones[u].battery, 0.15);
        double bv = std::max(drones[v].battery, 0.15);
        double alpha = 1.0 - beta;
        return alpha * (norm_d * norm_d) * 100.0 + beta * (1.0 / bu + 1.0 / bv) * 10.0;
    }

    void add_undirected_edge(int u, int v, double dist) {
        double w = compute_weight(u, v, dist);
        adj[u].push_back({v, w, dist});
        adj[v].push_back({u, w, dist});
        num_edges++;
    }

    // Kiem tra tinh lien thong bang DSU
    int count_components() const {
        int n = num_vertices();
        DisjointSetUnion dsu(n);
        for (int u = 0; u < n; ++u) {
            for (const auto& e : adj[u]) {
                if (u < e.to) {
                    dsu.unite(u, e.to);
                }
            }
        }
        return dsu.components();
    }
};

// Vi du nho 6 drone dung cho Phan I.5 (tinh tay trong bao cao & Tab 2 Inspector)
inline DroneGraph create_example6_graph() {
    DroneGraph g;
    g.weight_model = WeightModel::Euclidean;
    g.radio_range = 11.0;  // dung 11/15 cap co d <= 11 m
    g.root_id = 0;
    // Toa do 3D chon sao cho khoang cach dep va truc quan
    g.drones = {
        {0, 0.0, 0.0, 10.0, 1.00, 0},   // D0 (Root/Master Drone)
        {1, 6.0, 0.0, 10.0, 0.92, 0},   // D1: d(0,1) = 6.0
        {2, 0.0, 8.0, 10.0, 0.85, 0},   // D2: d(0,2) = 8.0, d(1,2) = 10.0
        {3, 6.0, 8.0, 10.0, 0.78, 0},   // D3: d(1,3) = 8.0, d(2,3) = 6.0, d(0,3) = 10.0
        {4, 10.0, 4.0, 13.0, 0.65, 0},  // D4: d(1,4) = sqrt(16+16+9)=6.403, d(3,4) = sqrt(16+16+9)=6.403
        {5, 3.0, 12.0, 14.0, 0.90, 0}   // D5: d(2,5) = sqrt(9+16+16)=6.403, d(3,5) = sqrt(9+16+16)=6.403
    };
    g.reset_edges();

    // Bo canh ro rang de minh hoa day du DECREASE-KEY va EXTRACT-MIN trong Binomial Heap
    auto add_pair = [&](int u, int v) {
        double d = DroneGraph::euclidean_dist(g.drones[u], g.drones[v]);
        g.add_undirected_edge(u, v, d);
    };
    add_pair(0, 1);  // 6.00
    add_pair(0, 2);  // 8.00
    add_pair(0, 3);  // 10.00
    add_pair(1, 2);  // 10.00
    add_pair(1, 3);  // 8.00
    add_pair(1, 4);  // 6.4031
    add_pair(2, 3);  // 6.00
    add_pair(2, 5);  // 6.4031
    add_pair(3, 4);  // 6.4031
    add_pair(3, 5);  // 6.4031
    add_pair(4, 5);  // sqrt(49+64+1) = 10.6771
    return g;
}

// Sinh toa do 3D cho cac doi hinh Drone Show thuc te
inline std::vector<Drone> generate_formation(const std::string& formation,
                                             int n,
                                             uint32_t seed = 42,
                                             int num_clusters = 4) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> batt_dist(0.25, 1.0);
    std::uniform_real_distribution<double> jitter(-0.8, 0.8);

    std::vector<Drone> drones(n);
    double scale = std::cbrt(static_cast<double>(std::max(n, 1))) * 8.5;

    if (formation == "sphere") {
        // Fibonacci Sphere: phan bo deu tren mat cau 3D
        double radius = std::sqrt(static_cast<double>(std::max(n, 1))) * 3.8;
        double golden_angle = kPi * (3.0 - std::sqrt(5.0));
        for (int i = 0; i < n; ++i) {
            double y = 1.0 - (2.0 * (i + 0.5)) / std::max(n, 1);
            double r_at_y = std::sqrt(std::max(0.0, 1.0 - y * y));
            double theta = golden_angle * i;
            drones[i].id = i;
            drones[i].x = std::cos(theta) * r_at_y * radius;
            drones[i].y = std::sin(theta) * r_at_y * radius;
            drones[i].z = y * radius + radius + 15.0;
            drones[i].battery = (i == 0) ? 1.0 : batt_dist(rng);
            drones[i].cluster_id = (y >= 0.0) ? ((drones[i].x >= 0.0) ? 0 : 1)
                                              : ((drones[i].x >= 0.0) ? 2 : 3);
        }
    } else if (formation == "helix") {
        // Double Helix 3D (xoan oc kep nhieu tang)
        double radius = std::sqrt(static_cast<double>(std::max(n, 1))) * 1.8 + 12.0;
        double height = std::sqrt(static_cast<double>(std::max(n, 1))) * 6.0 + 30.0;
        double turns = std::max(3.0, std::sqrt(static_cast<double>(n)) * 0.25);
        for (int i = 0; i < n; ++i) {
            int strand = i % 2;
            double t = static_cast<double>(i) / std::max(n - 1, 1);
            double angle = t * turns * 2.0 * kPi + strand * kPi;
            drones[i].id = i;
            drones[i].x = radius * std::cos(angle) + jitter(rng);
            drones[i].y = radius * std::sin(angle) + jitter(rng);
            drones[i].z = t * height + 15.0;
            drones[i].battery = (i == 0) ? 1.0 : batt_dist(rng);
            drones[i].cluster_id = static_cast<int>(t * num_clusters) % num_clusters;
        }
    } else if (formation == "grid3d") {
        // Khoi lap phuong 3D (3D Cube Grid)
        int side = static_cast<int>(std::ceil(std::cbrt(static_cast<double>(std::max(n, 1)))));
        double spacing = 8.0;
        for (int i = 0; i < n; ++i) {
            int ix = i % side;
            int iy = (i / side) % side;
            int iz = i / (side * side);
            drones[i].id = i;
            drones[i].x = (ix - side / 2.0) * spacing + jitter(rng) * 0.4;
            drones[i].y = (iy - side / 2.0) * spacing + jitter(rng) * 0.4;
            drones[i].z = iz * spacing + 15.0 + jitter(rng) * 0.4;
            drones[i].battery = (i == 0) ? 1.0 : batt_dist(rng);
            drones[i].cluster_id = (ix >= side / 2 ? 1 : 0) + (iy >= side / 2 ? 2 : 0);
        }
    } else if (formation == "multi_cluster") {
        // K cum/tieu doi drone cat canh tu nhieu bai dap va hoi tu tren khong
        int K = std::max(2, num_clusters);
        double ring_r = std::cbrt(static_cast<double>(std::max(n, 1))) * 7.5 + 15.0;
        double cluster_spread = std::cbrt(static_cast<double>(std::max(n / K, 1))) * 5.2 + 4.0;
        std::normal_distribution<double> norm_d(0.0, cluster_spread * 0.55);

        for (int i = 0; i < n; ++i) {
            int cid = i % K;
            double ang = 2.0 * kPi * cid / K;
            double cx = ring_r * std::cos(ang);
            double cy = ring_r * std::sin(ang);
            double cz = 45.0 + (cid % 2) * 12.0;

            drones[i].id = i;
            drones[i].x = cx + norm_d(rng);
            drones[i].y = cy + norm_d(rng);
            drones[i].z = std::max(10.0, cz + norm_d(rng) * 0.7);
            drones[i].battery = (i == 0) ? 1.0 : batt_dist(rng);
            drones[i].cluster_id = cid;
        }
    } else {
        // Random 3D Swarm trong khong gian hop
        std::uniform_real_distribution<double> coord(-scale, scale);
        std::uniform_real_distribution<double> z_coord(15.0, 15.0 + scale * 1.4);
        for (int i = 0; i < n; ++i) {
            drones[i].id = i;
            drones[i].x = coord(rng);
            drones[i].y = coord(rng);
            drones[i].z = z_coord(rng);
            drones[i].battery = (i == 0) ? 1.0 : batt_dist(rng);
            drones[i].cluster_id = (drones[i].x >= 0 ? 1 : 0) + (drones[i].y >= 0 ? 2 : 0);
        }
    }

    // Chon drone gan tam nhat lam drone goc (hoac giu id 0)
    return drones;
}

struct GridKey {
    int ix, iy, iz;
    bool operator==(const GridKey& o) const {
        return ix == o.ix && iy == o.iy && iz == o.iz;
    }
};

struct GridKeyHash {
    size_t operator()(const GridKey& k) const {
        size_t h1 = std::hash<int>()(k.ix);
        size_t h2 = std::hash<int>()(k.iy);
        size_t h3 = std::hash<int>()(k.iz);
        return h1 ^ (h2 * 2654435761U) ^ (h3 * 2246822519U);
    }
};

// Dung do thi Unit Disk 3D nhanh bang 3D Spatial Grid Hashing: O(N * k)
// Neu auto_connect = true va do thi chua lien thong, tu dong them canh cau ngan nhat giua cac cum
inline DroneGraph build_spatial_drone_graph(const std::vector<Drone>& drones,
                                            double radio_range,
                                            WeightModel wmodel = WeightModel::Euclidean,
                                            int root_id = 0,
                                            bool auto_connect = true,
                                            int max_neighbors_cap = 28,
                                            double beta = 0.3) {
    DroneGraph g;
    g.beta = beta;
    g.drones = drones;
    g.radio_range = radio_range;
    g.weight_model = wmodel;
    g.root_id = (root_id >= 0 && root_id < static_cast<int>(drones.size())) ? root_id : 0;
    g.reset_edges();

    int n = g.num_vertices();
    if (n <= 1) return g;

    double cell = std::max(radio_range, 1e-3);
    std::unordered_map<GridKey, std::vector<int>, GridKeyHash> grid;
    grid.reserve(static_cast<size_t>(n) * 2);

    auto key_of = [&](const Drone& d) -> GridKey {
        return {
            static_cast<int>(std::floor(d.x / cell)),
            static_cast<int>(std::floor(d.y / cell)),
            static_cast<int>(std::floor(d.z / cell))
        };
    };

    for (int i = 0; i < n; ++i) {
        grid[key_of(drones[i])].push_back(i);
    }

    double r2 = radio_range * radio_range;
    DisjointSetUnion dsu(n);

    // Dung danh sach canh tam tranh trung lap va gioi han bac toi da neu mat do cuc bo qua day
    std::vector<std::vector<std::pair<double, int>>> candidates(n);
    for (int u = 0; u < n; ++u) {
        GridKey gk = key_of(drones[u]);
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dz = -1; dz <= 1; ++dz) {
                    auto it = grid.find({gk.ix + dx, gk.iy + dy, gk.iz + dz});
                    if (it == grid.end()) continue;
                    for (int v : it->second) {
                        if (v <= u) continue;
                        double ddx = drones[u].x - drones[v].x;
                        double ddy = drones[u].y - drones[v].y;
                        double ddz = drones[u].z - drones[v].z;
                        double d2 = ddx * ddx + ddy * ddy + ddz * ddz;
                        if (d2 <= r2) {
                            double dist = std::sqrt(d2);
                            candidates[u].push_back({dist, v});
                        }
                    }
                }
            }
        }
    }

    for (int u = 0; u < n; ++u) {
        if (max_neighbors_cap > 0 && static_cast<int>(candidates[u].size()) > max_neighbors_cap) {
            std::nth_element(candidates[u].begin(),
                             candidates[u].begin() + max_neighbors_cap,
                             candidates[u].end());
            candidates[u].resize(static_cast<size_t>(max_neighbors_cap));
        }
        for (const auto& p : candidates[u]) {
            g.add_undirected_edge(u, p.second, p.first);
            dsu.unite(u, p.second);
        }
    }

    // Neu auto_connect = true va van con nhieu thanh phan lien thong (do R_max nho),
    // noi cac thanh phan bang canh gan nhat de bao dam tinh lien thong cho thi nghiem
    if (auto_connect && dsu.components() > 1) {
        while (dsu.components() > 1) {
            std::unordered_map<int, std::vector<int>> comps;
            for (int i = 0; i < n; ++i) {
                comps[dsu.find(i)].push_back(i);
            }
            // Tim cap dai dien gan nhat giua cac cum
            std::vector<int> comp_ids;
            comp_ids.reserve(comps.size());
            for (const auto& kv : comps) comp_ids.push_back(kv.first);

            // Lay cum dau tien noi toi cum gan nhat
            int base_c = comp_ids[0];
            double best_d = std::numeric_limits<double>::infinity();
            int best_u = -1, best_v = -1;

            // Lay mau toi da 64 dinh moi cum de nhanh ngay ca khi N = 10000
            const auto& base_nodes = comps[base_c];
            size_t step_b = std::max<size_t>(1, base_nodes.size() / 64);

            for (size_t ci = 1; ci < comp_ids.size(); ++ci) {
                const auto& other_nodes = comps[comp_ids[ci]];
                size_t step_o = std::max<size_t>(1, other_nodes.size() / 64);
                for (size_t ib = 0; ib < base_nodes.size(); ib += step_b) {
                    int u = base_nodes[ib];
                    for (size_t io = 0; io < other_nodes.size(); io += step_o) {
                        int v = other_nodes[io];
                        double d = DroneGraph::euclidean_dist(drones[u], drones[v]);
                        if (d < best_d) {
                            best_d = d;
                            best_u = u;
                            best_v = v;
                        }
                    }
                }
            }
            if (best_u >= 0 && best_v >= 0) {
                g.add_undirected_edge(best_u, best_v, best_d);
                dsu.unite(best_u, best_v);
            } else {
                break;
            }
        }
    }

    return g;
}

// Dung do thi theo mat do kiem soat (dung cho Thi nghiem 2: Thua -> Trung binh -> Day)
inline DroneGraph build_density_drone_graph(const std::vector<Drone>& drones,
                                            double density,
                                            WeightModel wmodel = WeightModel::Euclidean,
                                            uint32_t seed = 123) {
    DroneGraph g;
    g.drones = drones;
    g.weight_model = wmodel;
    g.root_id = 0;
    g.radio_range = 1000.0;
    g.reset_edges();

    int n = g.num_vertices();
    if (n <= 1) return g;

    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> prob(0.0, 1.0);

    // Dam bao 1 cay khung co ban lien thong truoc (noi i voi i-1)
    std::vector<std::vector<bool>> has_edge(n, std::vector<bool>(n, false));
    for (int i = 1; i < n; ++i) {
        double d = DroneGraph::euclidean_dist(drones[i - 1], drones[i]);
        g.add_undirected_edge(i - 1, i, d);
        has_edge[i - 1][i] = has_edge[i][i - 1] = true;
    }

    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            if (has_edge[u][v]) continue;
            if (prob(rng) <= density) {
                double d = DroneGraph::euclidean_dist(drones[u], drones[v]);
                g.add_undirected_edge(u, v, d);
            }
        }
    }
    return g;
}

// Uoc luong ban kinh phu song phu hop cho tung doi hinh de do thi thưa va lien thong (k ~ 10-16)
inline double suggested_radio_range(const std::string& formation, int n) {
    if (formation == "sphere") {
        return 26.0;
    }
    if (formation == "helix") {
        return 28.0;
    }
    if (formation == "grid3d") {
        return 14.5;
    }
    if (formation == "multi_cluster") {
        return std::cbrt(static_cast<double>(std::max(n, 1))) * 3.8 + 12.0;
    }
    // random3d: the tich hop ~ (2*scale)^2 * (1.4*scale) = 5.6 * scale^3
    // de trung binh co ~15 lang gieng: (4/3)*pi*R^3 / V * n = 15 => R ~ 14.5
    return 17.5;
}

}  // namespace drone_mst
