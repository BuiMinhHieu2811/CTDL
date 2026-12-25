#include "min_cached_heap.h"

#include "op_count.h"

static void updateMin(MinCachedHeap& C) {
    C.min = C.H.head;
    if (C.min == NIL) return;
    for (BinomialNode* x = C.min->sibling; x != NIL; x = x->sibling) {
        if (less(x->key, C.min->key)) C.min = x;
    }
}

BinomialNode* minCachedMinimum(const MinCachedHeap& C) { return C.min; }

void minCachedInsert(MinCachedHeap& C, BinomialNode* x) {
    BINOMIAL_HEAP_INSERT(C.H, x);
    updateMin(C);
}

BinomialNode* minCachedExtractMin(MinCachedHeap& C) {
    op.extract_mins++;

    // Bước 1: gốc nhỏ nhất đã nhớ sẵn, không phải so sánh khóa để tìm.
    // Chỉ cần đi tới gốc đứng ngay trước nó để gỡ nó ra.
    BinomialNode* x = C.min;
    if (C.H.head == x) {
        C.H.head = x->sibling;
    } else {
        BinomialNode* prev_x = C.H.head;
        while (prev_x->sibling != x) prev_x = prev_x->sibling;
        prev_x->sibling = x->sibling;
    }

    // Bước 2, 3, 4 giống hệt BINOMIAL_HEAP_EXTRACT_MIN: đảo ngược các con của x rồi UNION
    BinomialHeap H1 = MAKE_BINOMIAL_HEAP();
    BinomialNode* c = x->child;
    while (c != NIL) {
        BinomialNode* next_c = c->sibling;
        c->p = NIL;
        c->sibling = H1.head;
        H1.head = c;
        c = next_c;
    }
    C.H = BINOMIAL_HEAP_UNION(C.H, H1);

    updateMin(C);        // tìm gốc nhỏ nhất mới để nhớ cho lần sau
    return x;
}

void minCachedDecreaseKey(MinCachedHeap& C, BinomialNode* x, double k, std::vector<BinomialNode*>& node_ptr) {
    int id = x->id;
    BINOMIAL_HEAP_DECREASE_KEY(C.H, x, k, node_ptr);
    BinomialNode* y = node_ptr[id];                      // nút đang chứa id sau khi nổi lên
    if (y->p == NIL && less(y->key, C.min->key)) C.min = y;
}
