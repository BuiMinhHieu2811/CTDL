#include "min_cached_heap.h"

MinCachedBinomialHeap::MinCachedBinomialHeap(int n) : BinomialHeap(n) {}

BinomialNode* MinCachedBinomialHeap::minimum() const { return min_node; }

void MinCachedBinomialHeap::insert(double key, int id) {
    BinomialHeap::insert(key, id);
    updateMin();
}

void MinCachedBinomialHeap::unite(MinCachedBinomialHeap& other) {
    BinomialHeap::unite(other);
    other.min_node = nullptr;
    updateMin();
}

Item MinCachedBinomialHeap::extractMin() {
    Item result = BinomialHeap::extractMin();
    updateMin();
    return result;
}

void MinCachedBinomialHeap::decreaseKey(int id, double new_key) {
    BinomialHeap::decreaseKey(id, new_key);
    BinomialNode* x = node_ptr[id];
    if (x->p == nullptr) {           // nổi tới gốc thì mới có thể là nhỏ nhất
        count.comparisons++;
        if (x->key < min_node->key) min_node = x;
    }
}

void MinCachedBinomialHeap::remove(int id) {
    decreaseKey(id, -INF);
    extractMin();
}

void MinCachedBinomialHeap::updateMin() {
    min_node = head;
    if (head == nullptr) return;
    for (BinomialNode* x = head->sibling; x != nullptr; x = x->sibling) {
        count.comparisons++;
        if (x->key < min_node->key) min_node = x;
    }
}
