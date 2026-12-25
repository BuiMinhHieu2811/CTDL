#pragma once
// MST-MERGEABLE-HEAP DÙNG ĐỐNG NHỊ PHÂN, để so sánh thời gian với MST_MERGEABLE_HEAP.

#include "drone_graph.h"
#include "spanning_tree.h"

SpanningTree mergeableBinary(const DroneGraph& G);
