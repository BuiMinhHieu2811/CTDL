#pragma once
// THUẬT TOÁN PRIM dùng đống nhị thức (slide 3).

#include "drone_graph.h"
#include "spanning_tree.h"

// G: đồ thị, trọng số w(u, v) nằm sẵn trong danh sách kề.  r: đỉnh xuất phát (drone chỉ huy).
SpanningTree MST_PRIM(const DroneGraph& G, int r);
