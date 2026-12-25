#pragma once
// ĐỐNG NHỊ PHÂN (Binary Heap) - dùng để so sánh với đống nhị thức.
//
// Lưu trong một mảng liên tiếp: con của phần tử i nằm ở 2i+1 và 2i+2.
// Nhờ liên tiếp trong bộ nhớ nên chạy nhanh, nhưng UNION phải dựng lại cả mảng: Theta(n).

#include <vector>

#include "heap_common.h"

class BinaryHeap {
public:
    OpCount count;

    // n > 0: mã số nằm trong 0..n-1 và cần dùng DECREASE-KEY.  n = 0: không cần.
    explicit BinaryHeap(int n = 0);

    bool empty() const;
    void insert(double key, int id);           // O(lg n)
    Item extractMin();                         // O(lg n)
    void decreaseKey(int id, double new_key);  // O(lg n)
    void unite(BinaryHeap& other);             // Theta(n): phải dựng lại cả mảng

private:
    std::vector<Item> items;
    std::vector<int> position;                 // position[id] = vị trí của id trong mảng items

    void remember(int i);
    void swapItems(int i, int j);
    bool less(int i, int j);
    void moveUp(int i);
    void moveDown(int i);
};
