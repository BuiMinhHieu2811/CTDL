#include "fibonacci_heap.h"

#include <utility>

FibonacciHeap::FibonacciHeap(int n) : node_ptr(n, nullptr) {}

FibonacciHeap::~FibonacciHeap() { deleteCircle(min); }

bool FibonacciHeap::empty() const { return min == nullptr; }

// INSERT - O(1)
void FibonacciHeap::insert(double key, int id) {
    count.inserts++;
    FibonacciNode* x = new FibonacciNode(key, id);
    if (!node_ptr.empty()) node_ptr[id] = x;
    addRoot(x);
}

// EXTRACT-MIN - O(lg n) khấu hao
Item FibonacciHeap::extractMin() {
    count.extract_mins++;
    FibonacciNode* z = min;

    // Đưa các con của z lên danh sách gốc
    for (FibonacciNode* c : circleToList(z->child)) {
        takeOut(c);
        c->parent = nullptr;
        c->mark = false;
        putAfter(min, c);
    }

    // Gỡ z ra, rồi dọn dẹp các gốc còn lại
    if (z->right == z) {
        min = nullptr;
    } else {
        min = z->right;
        takeOut(z);
        consolidate();
    }

    Item result = {z->key, z->id};
    delete z;
    return result;
}

// DECREASE-KEY - O(1) khấu hao: nếu nhỏ hơn cha thì cắt hẳn ra thành một gốc mới
void FibonacciHeap::decreaseKey(int id, double new_key) {
    count.decrease_keys++;
    FibonacciNode* x = node_ptr[id];
    x->key = new_key;

    FibonacciNode* y = x->parent;
    if (y != nullptr) {
        count.comparisons++;
        if (x->key < y->key) {
            cut(x);
            cascadingCut(y);
        }
    }
    count.comparisons++;
    if (x->key < min->key) min = x;
}

// ----- Thao tác trên vòng tròn hai chiều -----
void FibonacciHeap::putAfter(FibonacciNode* a, FibonacciNode* x) {
    x->left = a;
    x->right = a->right;
    a->right->left = x;
    a->right = x;
}

void FibonacciHeap::takeOut(FibonacciNode* x) {
    x->left->right = x->right;
    x->right->left = x->left;
    x->left = x->right = x;
}

std::vector<FibonacciNode*> FibonacciHeap::circleToList(FibonacciNode* start) {
    std::vector<FibonacciNode*> list;
    if (start == nullptr) return list;
    FibonacciNode* x = start;
    do {
        list.push_back(x);
        x = x->right;
    } while (x != start);
    return list;
}

// Thêm một gốc, cập nhật min
void FibonacciHeap::addRoot(FibonacciNode* x) {
    if (min == nullptr) {
        min = x;
        return;
    }
    putAfter(min, x);
    count.comparisons++;
    if (x->key < min->key) min = x;
}

// Ghép các gốc cùng bậc cho tới khi mỗi bậc chỉ còn một cây
void FibonacciHeap::consolidate() {
    std::vector<FibonacciNode*> roots = circleToList(min);
    if ((int)roots.size() > count.max_roots) count.max_roots = (int)roots.size();

    std::vector<FibonacciNode*> tree_of_degree(64, nullptr);
    for (FibonacciNode* x : roots) {
        while (tree_of_degree[x->degree] != nullptr) {
            int d = x->degree;
            FibonacciNode* y = tree_of_degree[d];
            count.comparisons++;
            if (x->key > y->key) std::swap(x, y);
            makeChild(y, x);              // x tăng một bậc
            tree_of_degree[d] = nullptr;
        }
        tree_of_degree[x->degree] = x;
    }

    min = nullptr;
    for (FibonacciNode* x : tree_of_degree) {
        if (x == nullptr) continue;
        x->left = x->right = x;
        addRoot(x);
    }
}

void FibonacciHeap::makeChild(FibonacciNode* y, FibonacciNode* x) {
    count.links++;
    takeOut(y);
    y->parent = x;
    y->mark = false;
    if (x->child == nullptr) x->child = y;
    else putAfter(x->child, y);
    x->degree++;
}

// Cắt x khỏi cha, đưa lên danh sách gốc
void FibonacciHeap::cut(FibonacciNode* x) {
    FibonacciNode* y = x->parent;
    if (x->right == x) y->child = nullptr;
    else if (y->child == x) y->child = x->right;
    takeOut(x);
    y->degree--;
    x->parent = nullptr;
    x->mark = false;
    putAfter(min, x);
}

// Cha mất con lần đầu: đánh dấu. Mất lần thứ hai: cắt luôn cả cha.
void FibonacciHeap::cascadingCut(FibonacciNode* y) {
    while (y->parent != nullptr) {
        if (!y->mark) {
            y->mark = true;
            return;
        }
        FibonacciNode* z = y->parent;
        cut(y);
        y = z;
    }
}

void FibonacciHeap::deleteCircle(FibonacciNode* start) {
    for (FibonacciNode* x : circleToList(start)) {
        deleteCircle(x->child);
        delete x;
    }
}
