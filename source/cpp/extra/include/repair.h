#pragma once
// KHÔI PHỤC KHI DRONE HỎNG (mục 4.3)
//
// Khi vài drone hỏng, cây khung đứt thành nhiều mảnh. Thay vì chạy lại Prim từ đầu:
// giữ nguyên các cạnh còn tốt, chỉ tìm những cạnh nhẹ nhất để nối các mảnh lại.

#include <vector>

#include "drone_graph.h"
#include "spanning_tree.h"

struct RepairResult {
    SpanningTree T;                     // cây sau khi khôi phục
    std::vector<TreeEdge> new_edges;    // các cạnh mới thêm để nối lại
    int kept_edges = 0;                 // số cạnh cũ giữ lại được
    int pieces = 0;                     // số mảnh sau khi hỏng
};

// failed[v] = true nếu drone v bị hỏng
RepairResult repairTree(const DroneGraph& G, const SpanningTree& old_tree, const std::vector<char>& failed);

// Đồ thị chỉ còn các cạnh giữa những drone còn sống (để so sánh: chạy lại Prim từ đầu trên đồ thị này)
DroneGraph removeFailed(const DroneGraph& G, const std::vector<char>& failed);

// Chọn ngẫu nhiên một số drone bị hỏng (không bao giờ chọn drone chỉ huy số 0)
std::vector<int> pickFailedDrones(int n, double percent, unsigned seed);

// Đổi danh sách mã số thành bảng đánh dấu failed[v]
std::vector<char> markFailed(int n, const std::vector<int>& failed_ids);
