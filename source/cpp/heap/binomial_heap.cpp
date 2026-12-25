// ĐỐNG NHỊ THỨC - nội dung các thao tác, viết theo mã giả trong Lecture 9.

#include "binomial_heap.h"

#include <utility>

// n > 0: mã số nằm trong 0..n-1 và cần dùng DECREASE-KEY.  n = 0: không cần.
BinomialHeap::BinomialHeap(int n) : node_ptr(n, nullptr) {}

BinomialHeap::~BinomialHeap() { deleteTrees(head); }

bool BinomialHeap::empty() const { return head == nullptr; }

// MINIMUM - O(lg n): phần tử nhỏ nhất chắc chắn là một trong các gốc
BinomialNode* BinomialHeap::minimum() const {
    BinomialNode* min = head;
    for (BinomialNode* x = head; x != nullptr; x = x->sibling) {
        if (x->key < min->key) min = x;
    }
    return min;
}

// INSERT - O(lg n): coi phần tử mới là một đống chỉ có một cây B0, rồi hợp nhất
void BinomialHeap::insert(double key, int id) {
    count.inserts++;
    BinomialNode* x = new BinomialNode(key, id);
    remember(x);
    uniteRoots(x);
}

// UNION - O(lg n): gộp đống other vào đống này, sau đó other rỗng
void BinomialHeap::unite(BinomialHeap& other) {
    uniteRoots(other.head);
    other.head = nullptr;
}

// EXTRACT-MIN - O(lg n)
Item BinomialHeap::extractMin() {
    count.extract_mins++;

    // Bước 1: tìm gốc nhỏ nhất, nhớ cả gốc đứng ngay trước nó
    BinomialNode* min = head;
    BinomialNode* before_min = nullptr;
    for (BinomialNode* x = head; x->sibling != nullptr; x = x->sibling) {
        count.comparisons++;
        if (x->sibling->key < min->key) {
            min = x->sibling;
            before_min = x;
        }
    }

    // Bước 2: gỡ cây đó khỏi danh sách gốc
    if (before_min == nullptr) head = min->sibling;
    else before_min->sibling = min->sibling;

    // Bước 3: các con của min đang có bậc GIẢM dần (k-1, ..., 1, 0).
    //         Đảo ngược lại thành TĂNG dần thì được một đống nhị thức hợp lệ.
    BinomialNode* reversed = nullptr;
    for (BinomialNode* c = min->child; c != nullptr;) {
        BinomialNode* next = c->sibling;
        c->p = nullptr;
        c->sibling = reversed;
        reversed = c;
        c = next;
    }

    // Bước 4: hợp nhất các con trở lại đống
    if (reversed != nullptr) uniteRoots(reversed);

    Item result = {min->key, min->id};
    if (!node_ptr.empty()) node_ptr[min->id] = nullptr;
    delete min;
    return result;
}

// DECREASE-KEY - O(lg n): giảm khóa rồi cho phần tử nổi dần lên phía gốc
void BinomialHeap::decreaseKey(int id, double new_key) {
    count.decrease_keys++;
    BinomialNode* y = node_ptr[id];
    y->key = new_key;
    while (y->p != nullptr) {
        BinomialNode* z = y->p;
        count.comparisons++;
        if (y->key >= z->key) break;   // cha đã nhỏ hơn: dừng

        count.key_swaps++;
        std::swap(y->key, z->key);
        std::swap(y->id, z->id);
        remember(y);                   // hai phần tử vừa đổi chỗ,
        remember(z);                   // phải ghi lại vị trí mới của cả hai
        y = z;
    }
}

// DELETE - O(lg n): giảm khóa xuống âm vô cùng cho nổi lên gốc, rồi rút ra
void BinomialHeap::remove(int id) {
    decreaseKey(id, -INF);
    extractMin();
}

void BinomialHeap::remember(BinomialNode* x) {
    if (!node_ptr.empty()) node_ptr[x->id] = x;
}

// BINOMIAL-LINK - O(1): gắn cây gốc y làm con trái nhất của z.
// Hai cây bậc k ghép lại thành một cây bậc k + 1.
void BinomialHeap::link(BinomialNode* y, BinomialNode* z) {
    count.links++;
    y->p = z;
    y->sibling = z->child;
    z->child = y;
    z->degree++;
}

// BINOMIAL-HEAP-MERGE - O(lg n): trộn hai danh sách gốc theo bậc tăng dần
// (giống bước trộn của Merge Sort)
BinomialNode* BinomialHeap::merge(BinomialNode* a, BinomialNode* b) {
    if (a == nullptr) return b;
    if (b == nullptr) return a;
    if (a->degree <= b->degree) {
        a->sibling = merge(a->sibling, b);
        return a;
    }
    b->sibling = merge(a, b->sibling);
    return b;
}

// BINOMIAL-HEAP-UNION - O(lg n): giống cộng hai số nhị phân có nhớ.
// Sau khi trộn, hai cây cùng bậc đứng cạnh nhau sẽ được ghép thành cây bậc lớn hơn.
void BinomialHeap::uniteRoots(BinomialNode* other) {
    count.unions++;
    head = merge(head, other);
    if (head == nullptr) return;

    BinomialNode* prev = nullptr;
    BinomialNode* x = head;
    BinomialNode* next = x->sibling;
    int roots = 1;

    while (next != nullptr) {
        count.union_steps++;
        bool different_degree = (x->degree != next->degree);
        bool three_in_a_row = (next->sibling != nullptr && next->sibling->degree == x->degree);

        if (different_degree || three_in_a_row) {
            // Trường hợp 1: hai cây khác bậc              -> bước tiếp
            // Trường hợp 2: ba cây liên tiếp cùng bậc     -> bước tiếp, lượt sau ghép hai cây sau
            prev = x;
            x = next;
            roots++;
        } else {
            count.comparisons++;
            if (x->key <= next->key) {
                // Trường hợp 3: gốc x nhỏ hơn -> next trở thành con của x
                x->sibling = next->sibling;
                link(next, x);
            } else {
                // Trường hợp 4: gốc next nhỏ hơn -> x trở thành con của next
                if (prev == nullptr) head = next;
                else prev->sibling = next;
                link(x, next);
                x = next;
            }
        }
        next = x->sibling;
    }
    if (roots > count.max_roots) count.max_roots = roots;
}

void BinomialHeap::deleteTrees(BinomialNode* x) {
    while (x != nullptr) {
        BinomialNode* next = x->sibling;
        deleteTrees(x->child);
        delete x;
        x = next;
    }
}
