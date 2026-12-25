#pragma once
// ĐỐNG NHỊ THỨC (Binomial Heap) - viết theo mã giả trong Lecture 9.
//
// Một đống nhị thức là một danh sách các cây nhị thức, bậc tăng dần:
//
//     head -> [B0] -> [B2] -> [B3] -> NIL        (nối với nhau bằng sibling)
//
//   - Trong mỗi cây, khóa của cha luôn <= khóa của con, nên gốc là nhỏ nhất cây.
//   - Mỗi bậc có nhiều nhất một cây, nên n phần tử chỉ có tối đa lg(n) + 1 cây.

#include <vector>

#include "heap_common.h"

struct BinomialNode {
    double key;                        // khóa ưu tiên
    int id;                            // mã drone (hoặc số thứ tự cạnh)
    int degree = 0;                    // bậc = số con trực tiếp
    BinomialNode* p = nullptr;         // cha
    BinomialNode* child = nullptr;     // con trái nhất
    BinomialNode* sibling = nullptr;   // anh em bên phải (với gốc: cây kế tiếp)

    BinomialNode(double key, int id) : key(key), id(id) {}
};

class BinomialHeap {
public:
    BinomialNode* head = nullptr;           // cây đầu tiên trong danh sách gốc
    std::vector<BinomialNode*> node_ptr;    // node_ptr[id] = nút đang chứa id (để DECREASE-KEY tìm nhanh)
    OpCount count;                          // đếm số thao tác

    // n > 0: mã số nằm trong 0..n-1 và cần dùng DECREASE-KEY.  n = 0: không cần.
    explicit BinomialHeap(int n = 0);
    ~BinomialHeap();
    BinomialHeap(const BinomialHeap&) = delete;              // không cho sao chép đống
    BinomialHeap& operator=(const BinomialHeap&) = delete;

    bool empty() const;
    BinomialNode* minimum() const;            // MINIMUM       O(lg n)
    void insert(double key, int id);          // INSERT        O(lg n)
    void unite(BinomialHeap& other);          // UNION         O(lg n), sau đó other rỗng
    Item extractMin();                        // EXTRACT-MIN   O(lg n)
    void decreaseKey(int id, double new_key); // DECREASE-KEY  O(lg n)
    void remove(int id);                      // DELETE        O(lg n)

private:
    void remember(BinomialNode* x);                               // cập nhật node_ptr cho nút x
    void link(BinomialNode* y, BinomialNode* z);                  // BINOMIAL-LINK: y thành con của z
    static BinomialNode* merge(BinomialNode* a, BinomialNode* b); // trộn hai danh sách gốc
    void uniteRoots(BinomialNode* other);                         // phần chính của UNION (4 trường hợp)
    static void deleteTrees(BinomialNode* x);                     // giải phóng bộ nhớ
};
