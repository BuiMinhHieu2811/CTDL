// ĐỐNG NHỊ THỨC - số ở cuối dòng là số dòng của mã giả trong slide.

#include "binomial_heap.h"

#include <stdexcept>
#include <utility>

#include "op_count.h"

BinomialHeap MAKE_BINOMIAL_HEAP() {
    BinomialHeap H;
    H.head = NIL;
    return H;
}

// Gốc nhỏ nhất trong danh sách các gốc chính là nút nhỏ nhất của đống
BinomialNode* BINOMIAL_HEAP_MINIMUM(const BinomialHeap& H) {
    BinomialNode* y = NIL;                  // 1
    BinomialNode* x = H.head;               // 2
    double min = INF;                       // 3
    while (x != NIL) {                      // 4
        if (less(x->key, min)) {            // 5
            min = x->key;                   // 6
            y = x;                          // 7
        }
        x = x->sibling;                     // 8
    }
    return y;                               // 9
}

// Gắn cây gốc y làm con trái nhất của z: hai cây B(k-1) thành một cây B(k)
void BINOMIAL_LINK(BinomialNode* y, BinomialNode* z) {
    y->p = z;                               // 1
    y->sibling = z->child;                  // 2
    z->child = y;                           // 3
    z->degree = z->degree + 1;              // 4
    op.links++;
}

// Trộn hai danh sách gốc thành một danh sách có bậc tăng dần, giống bước trộn của Merge Sort.
// (Slide chỉ mô tả bằng lời, không có mã giả.)
BinomialNode* BINOMIAL_HEAP_MERGE(BinomialHeap& H1, BinomialHeap& H2) {
    BinomialNode* a = H1.head;
    BinomialNode* b = H2.head;
    if (a == NIL) return b;
    if (b == NIL) return a;

    BinomialNode* first = NIL;              // đầu danh sách kết quả
    BinomialNode* last = NIL;               // cuối danh sách kết quả
    while (a != NIL && b != NIL) {
        BinomialNode* smaller;              // lấy gốc có bậc nhỏ hơn
        if (a->degree <= b->degree) {
            smaller = a;
            a = a->sibling;
        } else {
            smaller = b;
            b = b->sibling;
        }
        if (first == NIL) first = smaller;  // rồi nối vào cuối danh sách kết quả
        else last->sibling = smaller;
        last = smaller;
    }
    last->sibling = (a != NIL) ? a : b;     // nối phần còn thừa
    return first;
}

// Tạo và trả về đống mới H chứa mọi nút của H1 và H2. H1 và H2 bị hủy.
BinomialHeap BINOMIAL_HEAP_UNION(BinomialHeap& H1, BinomialHeap& H2) {
    op.unions++;
    BinomialHeap H = MAKE_BINOMIAL_HEAP();                          // 1
    H.head = BINOMIAL_HEAP_MERGE(H1, H2);                           // 2
    H1.head = NIL;                                                  // 3  giải phóng H1 và H2:
    H2.head = NIL;                                                  //    các nút đã chuyển hết sang H
    if (H.head == NIL)                                              // 4
        return H;                                                   // 5
    BinomialNode* prev_x = NIL;                                     // 6
    BinomialNode* x = H.head;                                       // 7
    BinomialNode* next_x = x->sibling;                              // 8
    while (next_x != NIL) {                                         // 9
        op.union_steps++;
        if (x->degree != next_x->degree ||                          // 10
            (next_x->sibling != NIL && next_x->sibling->degree == x->degree)) {
            prev_x = x;                                             // 11  trường hợp 1 và 2
            x = next_x;                                             // 12
        } else if (lessOrEqual(x->key, next_x->key)) {              // 13
            x->sibling = next_x->sibling;                           // 14  trường hợp 3
            BINOMIAL_LINK(next_x, x);                               // 15
        } else {
            if (prev_x == NIL)                                      // 16  trường hợp 4
                H.head = next_x;                                    // 17
            else
                prev_x->sibling = next_x;                           // 18
            BINOMIAL_LINK(x, next_x);                               // 19
            x = next_x;                                             // 20
        }
        next_x = x->sibling;                                        // 21
    }
    return H;                                                       // 22
}

void BINOMIAL_HEAP_INSERT(BinomialHeap& H, BinomialNode* x) {
    op.inserts++;
    BinomialHeap H1 = MAKE_BINOMIAL_HEAP();     // 1   (H1 là H' trong slide)
    x->p = NIL;                                 // 2
    x->child = NIL;                             // 3
    x->sibling = NIL;                           // 4
    x->degree = 0;                              // 5
    H1.head = x;                                // 6
    H = BINOMIAL_HEAP_UNION(H, H1);             // 7
}

BinomialNode* BINOMIAL_HEAP_EXTRACT_MIN(BinomialHeap& H) {
    op.extract_mins++;

    // 1: tìm gốc x có khóa nhỏ nhất, đem x ra khỏi danh sách các gốc của H
    BinomialNode* x = H.head;
    BinomialNode* prev_x = NIL;                 // gốc đứng ngay trước x
    for (BinomialNode* y = H.head; y->sibling != NIL; y = y->sibling) {
        if (less(y->sibling->key, x->key)) {
            prev_x = y;
            x = y->sibling;
        }
    }
    if (prev_x == NIL) H.head = x->sibling;
    else prev_x->sibling = x->sibling;

    // 2
    BinomialHeap H1 = MAKE_BINOMIAL_HEAP();     // (H1 là H' trong slide)

    // 3: đảo ngược thứ tự các con của x (bậc đang giảm dần thành tăng dần), gắn vào head[H']
    BinomialNode* c = x->child;
    while (c != NIL) {
        BinomialNode* next_c = c->sibling;
        c->p = NIL;
        c->sibling = H1.head;
        H1.head = c;
        c = next_c;
    }

    H = BINOMIAL_HEAP_UNION(H, H1);             // 4
    return x;                                   // 5
}

void BINOMIAL_HEAP_DECREASE_KEY(BinomialHeap& /*H*/, BinomialNode* x, double k,
                                std::vector<BinomialNode*>& node_ptr) {
    op.decrease_keys++;
    if (k > x->key)                                                 // 1
        throw std::invalid_argument("khoa moi lon hon khoa hien thoi");   // 2
    x->key = k;                                                     // 3
    BinomialNode* y = x;                                            // 4
    BinomialNode* z = y->p;                                         // 5
    while (z != NIL && less(y->key, z->key)) {                      // 6
        std::swap(y->key, z->key);                                  // 7
        std::swap(y->id, z->id);                                    // 8  thông tin phụ cũng đổi chỗ
        node_ptr[y->id] = y;                                        //    và ghi lại vị trí mới
        node_ptr[z->id] = z;
        op.key_swaps++;
        y = z;                                                      // 9
        z = y->p;                                                   // 10
    }
}

void BINOMIAL_HEAP_DELETE(BinomialHeap& H, BinomialNode* x, std::vector<BinomialNode*>& node_ptr) {
    BINOMIAL_HEAP_DECREASE_KEY(H, x, -INF, node_ptr);               // 1
    delete BINOMIAL_HEAP_EXTRACT_MIN(H);                            // 2
}

// ----- Phần tự thêm -----

BinomialNode* newNode(double key, int id) {
    BinomialNode* x = new BinomialNode;
    x->key = key;
    x->id = id;
    return x;
}

static void freeTree(BinomialNode* x) {         // xóa x, các con cháu và các anh em bên phải
    while (x != NIL) {
        BinomialNode* next = x->sibling;
        freeTree(x->child);
        delete x;
        x = next;
    }
}

void freeHeap(BinomialHeap& H) {
    freeTree(H.head);
    H.head = NIL;
}
