#pragma once
// BIẾN THỂ LƯU GỐC NHỎ NHẤT (mục 4.4): nhớ sẵn con trỏ tới gốc nhỏ nhất.
// MINIMUM còn O(1); đổi lại, sau mỗi INSERT / UNION / EXTRACT-MIN phải cập nhật con trỏ này.

#include "binomial_heap.h"

class MinCachedBinomialHeap : public BinomialHeap {
public:
    explicit MinCachedBinomialHeap(int n = 0);

    BinomialNode* minimum() const;            // O(1)
    void insert(double key, int id);
    void unite(MinCachedBinomialHeap& other);
    Item extractMin();
    void decreaseKey(int id, double new_key);
    void remove(int id);

private:
    BinomialNode* min_node = nullptr;         // gốc nhỏ nhất
    void updateMin();
};
