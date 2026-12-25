#pragma once
// KHÔI PHỤC KHI DRONE HỎNG (mục 4.3)
//
// Khi vài drone hỏng, cây khung đứt thành nhiều mảnh. Thay vì chạy lại Prim từ đầu:
// giữ nguyên các cạnh còn tốt, chỉ tìm những cạnh nhẹ nhất để nối các mảnh lại.

#include <vector>

#include "drone_graph.h"
#include "spanning_tree.h"

struct RepairResult {
    SpanningTree repaired;              // cây sau khi khôi phục
    std::vector<TreeEdge> new_edges;    // các cạnh mới thêm để nối lại
    int kept_edges = 0;                 // số cạnh cũ giữ lại được
    int pieces = 0;                     // số mảnh sau khi hỏng
    int reconnected = 0;                // số drone còn sống nối được với drone chỉ huy
    SpanningTree recomputed;            // để so sánh: chạy lại Prim trên các drone còn sống
};

RepairResult repairTree(const DroneGraph& g, const SpanningTree& old_tree, const std::vector<int>& failed_ids);
