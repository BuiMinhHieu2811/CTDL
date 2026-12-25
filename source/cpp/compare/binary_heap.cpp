#include "binary_heap.h"

#include <utility>

#include "op_count.h"

// Ghi lại vị trí của phần tử đang nằm ở ô i
static void savePosition(BinaryHeap& H, int i) {
    if (!H.position.empty()) H.position[H.items[i].id] = i;
}

static void swapItems(BinaryHeap& H, int i, int j) {
    op.key_swaps++;
    std::swap(H.items[i], H.items[j]);
    savePosition(H, i);
    savePosition(H, j);
}

static void moveUp(BinaryHeap& H, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!less(H.items[i].key, H.items[parent].key)) break;
        swapItems(H, i, parent);
        i = parent;
    }
}

static void moveDown(BinaryHeap& H, int i) {
    int n = H.items.size();
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < n && less(H.items[left].key, H.items[smallest].key)) smallest = left;
        if (right < n && less(H.items[right].key, H.items[smallest].key)) smallest = right;
        if (smallest == i) break;
        swapItems(H, i, smallest);
        i = smallest;
    }
}

BinaryHeap makeBinaryHeap(int n) {
    BinaryHeap H;
    H.items.reserve(n);
    H.position.assign(n, -1);
    return H;
}

void binaryInsert(BinaryHeap& H, double key, int id) {
    op.inserts++;
    H.items.push_back({key, id});
    int last = (int)H.items.size() - 1;
    savePosition(H, last);
    moveUp(H, last);
}

// Lấy phần tử đầu, đưa phần tử cuối lên thế chỗ rồi cho chìm xuống
Item binaryExtractMin(BinaryHeap& H) {
    op.extract_mins++;
    Item result = H.items[0];
    Item last = H.items.back();
    H.items.pop_back();
    if (!H.items.empty()) {
        H.items[0] = last;
        savePosition(H, 0);
        moveDown(H, 0);
    }
    return result;
}

void binaryDecreaseKey(BinaryHeap& H, int id, double k) {
    op.decrease_keys++;
    int i = H.position[id];
    H.items[i].key = k;
    moveUp(H, i);
}

// Nối hai mảng rồi dựng lại đống từ đầu (BUILD-HEAP)
void binaryUnion(BinaryHeap& H1, BinaryHeap& H2) {
    op.unions++;
    if (H2.items.empty()) return;
    H1.items.insert(H1.items.end(), H2.items.begin(), H2.items.end());
    H2.items.clear();
    for (int i = (int)H1.items.size() / 2 - 1; i >= 0; i--) moveDown(H1, i);
}
