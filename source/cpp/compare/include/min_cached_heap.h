#pragma once
// BIẾN THỂ LƯU GỐC NHỎ NHẤT (mục 4.4): đống nhị thức nhớ sẵn con trỏ tới gốc nhỏ nhất.
// MINIMUM còn O(1), và EXTRACT-MIN lấy luôn gốc đã nhớ, không phải tìm.
// Đổi lại, sau mỗi INSERT / EXTRACT-MIN phải duyệt các gốc để cập nhật con trỏ này.

#include <vector>

#include "binomial_heap.h"

struct MinCachedHeap {
    BinomialHeap H;
    BinomialNode* min = NIL;       // gốc nhỏ nhất
};

BinomialNode* minCachedMinimum(const MinCachedHeap& C);              // O(1)
void minCachedInsert(MinCachedHeap& C, BinomialNode* x);
BinomialNode* minCachedExtractMin(MinCachedHeap& C);
void minCachedDecreaseKey(MinCachedHeap& C, BinomialNode* x, double k, std::vector<BinomialNode*>& node_ptr);
