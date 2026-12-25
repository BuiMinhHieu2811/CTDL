#include "formations.h"

#include <algorithm>
#include <cmath>
#include <random>

const double PI = 3.14159265358979323846;

std::vector<Drone> makeFormation(const std::string& formation, int n, unsigned seed,
                                 int num_clusters) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> random_battery(0.25, 1.0);   // pin từ 25% đến 100%
    std::uniform_real_distribution<double> jitter(-0.8, 0.8);           // lệch vị trí ngẫu nhiên (mét)
    std::normal_distribution<double> gauss(0.0, 1.0);
    const double root2 = std::sqrt((double)n);
    const double root3 = std::cbrt((double)n);

    std::vector<Drone> drones(n);
    for (int i = 0; i < n; i++) {
        Drone& d = drones[i];
        d.id = i;

        if (formation == "sphere") {
            // Hình cầu: rải đều trên mặt cầu theo góc vàng
            double radius = root2 * 3.8;
            double golden_angle = PI * (3.0 - std::sqrt(5.0));
            double height = 1.0 - (2.0 * (i + 0.5)) / n;                // từ +1 xuống -1
            double ring = std::sqrt(std::max(0.0, 1.0 - height * height));
            double angle = golden_angle * i;
            d.x = std::cos(angle) * ring * radius;
            d.y = std::sin(angle) * ring * radius;
            d.z = height * radius + radius + 15.0;
            d.cluster = (height >= 0 ? 0 : 2) + (d.x >= 0 ? 0 : 1);

        } else if (formation == "helix") {
            // Xoắn ốc kép: drone chẵn và lẻ nằm trên hai dải đối diện
            double radius = root2 * 1.8 + 12.0;
            double height = root2 * 6.0 + 30.0;
            double turns = std::max(3.0, root2 * 0.25);
            double t = (double)i / std::max(n - 1, 1);                  // từ 0 đến 1
            double angle = t * turns * 2.0 * PI + (i % 2) * PI;
            d.x = radius * std::cos(angle) + jitter(rng);
            d.y = radius * std::sin(angle) + jitter(rng);
            d.z = t * height + 15.0;
            d.cluster = (int)(t * num_clusters) % num_clusters;

        } else if (formation == "grid3d") {
            // Khối lập phương: các drone cách nhau 8 m
            int side = (int)std::ceil(root3);
            double spacing = 8.0;
            int ix = i % side, iy = (i / side) % side, iz = i / (side * side);
            d.x = (ix - side / 2.0) * spacing + jitter(rng) * 0.4;
            d.y = (iy - side / 2.0) * spacing + jitter(rng) * 0.4;
            d.z = iz * spacing + 15.0 + jitter(rng) * 0.4;
            d.cluster = (ix >= side / 2 ? 1 : 0) + (iy >= side / 2 ? 2 : 0);

        } else if (formation == "multi_cluster") {
            // Nhiều nhóm: tâm các nhóm nằm trên một vòng tròn, drone rải quanh tâm
            int c = i % num_clusters;
            double ring_radius = root3 * 7.5 + 15.0;
            double spread = (std::cbrt((double)std::max(n / num_clusters, 1)) * 5.2 + 4.0) * 0.55;
            double angle = 2.0 * PI * c / num_clusters;
            d.x = ring_radius * std::cos(angle) + gauss(rng) * spread;
            d.y = ring_radius * std::sin(angle) + gauss(rng) * spread;
            d.z = std::max(10.0, 45.0 + (c % 2) * 12.0 + gauss(rng) * spread * 0.7);
            d.cluster = c;

        } else {
            // Ngẫu nhiên trong một khối hộp
            double half = root3 * 8.5;
            std::uniform_real_distribution<double> side(-half, half), up(15.0, 15.0 + half * 1.4);
            d.x = side(rng);
            d.y = side(rng);
            d.z = up(rng);
            d.cluster = (d.x >= 0 ? 1 : 0) + (d.y >= 0 ? 2 : 0);
        }

        if (i > 0) d.battery = random_battery(rng);   // drone chỉ huy (số 0) luôn đầy pin
    }
    return drones;
}

// Tầm sóng R_max cho từng đội hình, chọn để mỗi drone có khoảng 10-16 láng giềng
double suggestedRange(const std::string& formation, int n) {
    if (formation == "sphere") return 26.0;
    if (formation == "helix") return 28.0;
    if (formation == "grid3d") return 14.5;
    if (formation == "multi_cluster") return std::cbrt((double)n) * 3.8 + 12.0;
    return 17.5;
}
