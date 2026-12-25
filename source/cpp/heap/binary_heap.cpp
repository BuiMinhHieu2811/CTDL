#include "binary_heap.h"

#include <utility>

// n > 0: mã số nằm trong 0..n-1 và cần dùng DECREASE-KEY.  n = 0: không cần.
BinaryHeap::BinaryHeap(int n) : position(n, -1) { items.reserve(n); }

bool BinaryHeap::empty() const { return items.empty(); }

void BinaryHeap::insert(double key, int id) {
    count.inserts++;
    items.push_back({key, id});
    int last = (int)items.size() - 1;
    remember(last);
    moveUp(last);
}

// EXTRACT-MIN - O(lg n): lấy phần tử đầu, đưa phần tử cuối lên thế chỗ rồi cho chìm xuống
Item BinaryHeap::extractMin() {
    count.extract_mins++;
    Item result = items[0];
    if (!position.empty()) position[result.id] = -1;
    Item last = items.back();
    items.pop_back();
    if (!items.empty()) {
        items[0] = last;
        remember(0);
        moveDown(0);
    }
    return result;
}

// DECREASE-KEY - O(lg n)
void BinaryHeap::decreaseKey(int id, double new_key) {
    count.decrease_keys++;
    int i = position[id];
    items[i].key = new_key;
    moveUp(i);
}

// UNION - Theta(n): nối hai mảng rồi dựng lại đống từ đầu (BUILD-HEAP)
void BinaryHeap::unite(BinaryHeap& other) {
    count.unions++;
    if (other.items.empty()) return;
    items.insert(items.end(), other.items.begin(), other.items.end());
    other.items.clear();
    for (int i = (int)items.size() / 2 - 1; i >= 0; i--) moveDown(i);
}

void BinaryHeap::remember(int i) {
    if (!position.empty()) position[items[i].id] = i;
}

void BinaryHeap::swapItems(int i, int j) {
    count.key_swaps++;
    std::swap(items[i], items[j]);
    remember(i);
    remember(j);
}

bool BinaryHeap::less(int i, int j) {
    count.comparisons++;
    return items[i].key < items[j].key;
}

void BinaryHeap::moveUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!less(i, parent)) break;
        swapItems(i, parent);
        i = parent;
    }
}

void BinaryHeap::moveDown(int i) {
    int n = (int)items.size();
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < n && less(left, smallest)) smallest = left;
        if (right < n && less(right, smallest)) smallest = right;
        if (smallest == i) break;
        swapItems(i, smallest);
        i = smallest;
    }
}
