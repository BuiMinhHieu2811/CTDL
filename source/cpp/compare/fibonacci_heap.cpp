#include "fibonacci_heap.h"

#include <utility>
#include <vector>

#include "op_count.h"

// ----- Thao tác trên vòng tròn hai chiều -----

static void putAfter(FibonacciNode* a, FibonacciNode* x) {
    x->left = a;
    x->right = a->right;
    a->right->left = x;
    a->right = x;
}

static void takeOut(FibonacciNode* x) {
    x->left->right = x->right;
    x->right->left = x->left;
    x->left = x->right = x;
}

static std::vector<FibonacciNode*> circleToList(FibonacciNode* start) {
    std::vector<FibonacciNode*> list;
    if (start == nullptr) return list;
    FibonacciNode* x = start;
    do {
        list.push_back(x);
        x = x->right;
    } while (x != start);
    return list;
}

// ----- Các bước phụ -----

// Thêm một gốc, cập nhật min
static void addRoot(FibonacciHeap& H, FibonacciNode* x) {
    if (H.min == nullptr) {
        H.min = x;
        return;
    }
    putAfter(H.min, x);
    if (less(x->key, H.min->key)) H.min = x;
}

static void makeChild(FibonacciNode* y, FibonacciNode* x) {
    op.links++;
    takeOut(y);
    y->parent = x;
    y->mark = false;
    if (x->child == nullptr) x->child = y;
    else putAfter(x->child, y);
    x->degree++;
}

// Ghép các gốc cùng bậc cho tới khi mỗi bậc chỉ còn một cây
static void consolidate(FibonacciHeap& H) {
    std::vector<FibonacciNode*> tree_of_degree(64, nullptr);
    for (FibonacciNode* x : circleToList(H.min)) {
        while (tree_of_degree[x->degree] != nullptr) {
            int d = x->degree;
            FibonacciNode* y = tree_of_degree[d];
            if (less(y->key, x->key)) std::swap(x, y);
            makeChild(y, x);              // x tăng một bậc
            tree_of_degree[d] = nullptr;
        }
        tree_of_degree[x->degree] = x;
    }

    H.min = nullptr;
    for (FibonacciNode* x : tree_of_degree) {
        if (x == nullptr) continue;
        x->left = x->right = x;
        addRoot(H, x);
    }
}

// Cắt x khỏi cha, đưa lên danh sách gốc
static void cut(FibonacciHeap& H, FibonacciNode* x) {
    FibonacciNode* y = x->parent;
    if (x->right == x) y->child = nullptr;
    else if (y->child == x) y->child = x->right;
    takeOut(x);
    y->degree--;
    x->parent = nullptr;
    x->mark = false;
    putAfter(H.min, x);
}

// Cha mất con lần đầu: đánh dấu. Mất lần thứ hai: cắt luôn cả cha.
static void cascadingCut(FibonacciHeap& H, FibonacciNode* y) {
    while (y->parent != nullptr) {
        if (!y->mark) {
            y->mark = true;
            return;
        }
        FibonacciNode* z = y->parent;
        cut(H, y);
        y = z;
    }
}

// ----- Các thao tác chính -----

FibonacciNode* fibonacciInsert(FibonacciHeap& H, double key, int id) {
    op.inserts++;
    FibonacciNode* x = new FibonacciNode;
    x->key = key;
    x->id = id;
    x->left = x->right = x;
    addRoot(H, x);
    return x;
}

FibonacciNode* fibonacciExtractMin(FibonacciHeap& H) {
    op.extract_mins++;
    FibonacciNode* z = H.min;

    // Đưa các con của z lên danh sách gốc
    for (FibonacciNode* c : circleToList(z->child)) {
        takeOut(c);
        c->parent = nullptr;
        c->mark = false;
        putAfter(H.min, c);
    }

    // Gỡ z ra, rồi dọn dẹp các gốc còn lại
    if (z->right == z) {
        H.min = nullptr;
    } else {
        H.min = z->right;
        takeOut(z);
        consolidate(H);
    }
    return z;
}

// Nếu nhỏ hơn cha thì cắt hẳn ra thành một gốc mới
void fibonacciDecreaseKey(FibonacciHeap& H, FibonacciNode* x, double k) {
    op.decrease_keys++;
    x->key = k;
    FibonacciNode* y = x->parent;
    if (y != nullptr && less(x->key, y->key)) {
        cut(H, x);
        cascadingCut(H, y);
    }
    if (less(x->key, H.min->key)) H.min = x;
}
