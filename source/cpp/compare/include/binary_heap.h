#pragma once
// ĐỐNG NHỊ PHÂN (Binary Heap) - để so sánh với đống nhị thức.
//
// Lưu trong một mảng liên tiếp: con của phần tử i nằm ở 2i+1 và 2i+2.
// Nhờ liên tiếp trong bộ nhớ nên chạy nhanh, nhưng UNION phải dựng lại cả mảng: Theta(n).

#include <vector>

struct Item {
    double key;
    int id;
};

struct BinaryHeap {
    std::vector<Item> items;
    std::vector<int> position;     // position[id] = vị trí của id trong mảng items (chỉ có khi cần DECREASE-KEY)
};

BinaryHeap makeBinaryHeap(int n = 0);     // n > 0: mã số nằm trong 0..n-1 và cần dùng DECREASE-KEY
void binaryInsert(BinaryHeap& H, double key, int id);         // O(lg n)
Item binaryExtractMin(BinaryHeap& H);                         // O(lg n)
void binaryDecreaseKey(BinaryHeap& H, int id, double k);      // O(lg n)
void binaryUnion(BinaryHeap& H1, BinaryHeap& H2);             // Theta(n): gộp H2 vào H1, H2 thành rỗng
