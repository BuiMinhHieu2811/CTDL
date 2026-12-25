#pragma once
// ĐỐNG NHỊ THỨC (Binomial Heap) - theo Lecture 9.
//
//     head[H] -> [B0] -> [B2] -> [B3] -> NIL        (các gốc nối nhau bằng sibling, bậc tăng dần)
//
// Hàm viết HOA là hàm có trong slide, cùng tên và cùng thứ tự dòng. Hàm viết thường là phần tự thêm.

#include <cstddef>
#include <limits>
#include <vector>

constexpr std::nullptr_t NIL = nullptr;
const double INF = std::numeric_limits<double>::infinity();

struct BinomialNode {
    double key;                      // key[x]: khóa
    int id;                          // thông tin phụ: mã drone (Prim) hoặc số thứ tự cạnh (MST-MERGEABLE-HEAP)
    int degree = 0;                  // degree[x]: bậc = số con
    BinomialNode* p = NIL;           // p[x]: cha
    BinomialNode* child = NIL;       // child[x]: con bên trái nhất
    BinomialNode* sibling = NIL;     // sibling[x]: anh em ngay bên phải
};

struct BinomialHeap {
    BinomialNode* head = NIL;        // head[H]: gốc đầu tiên trong danh sách các gốc
};

BinomialHeap  MAKE_BINOMIAL_HEAP();                                         // O(1)
BinomialNode* BINOMIAL_HEAP_MINIMUM(const BinomialHeap& H);                 // O(lg n)
void          BINOMIAL_LINK(BinomialNode* y, BinomialNode* z);              // O(1)
BinomialNode* BINOMIAL_HEAP_MERGE(BinomialHeap& H1, BinomialHeap& H2);      // O(lg n)
BinomialHeap  BINOMIAL_HEAP_UNION(BinomialHeap& H1, BinomialHeap& H2);      // O(lg n)
void          BINOMIAL_HEAP_INSERT(BinomialHeap& H, BinomialNode* x);       // O(lg n)
BinomialNode* BINOMIAL_HEAP_EXTRACT_MIN(BinomialHeap& H);                   // O(lg n)

// Khác slide một điểm: có thêm node_ptr, với node_ptr[id] = nút đang chứa id.
// DECREASE-KEY đổi chỗ thông tin giữa các nút, nên phải ghi lại vị trí mới vào node_ptr.
void BINOMIAL_HEAP_DECREASE_KEY(BinomialHeap& H, BinomialNode* x, double k,
                                std::vector<BinomialNode*>& node_ptr);      // O(lg n)
void BINOMIAL_HEAP_DELETE(BinomialHeap& H, BinomialNode* x,
                          std::vector<BinomialNode*>& node_ptr);            // O(lg n)

BinomialNode* newNode(double key, int id);    // tạo một nút mới
void freeHeap(BinomialHeap& H);               // xóa mọi nút còn lại trong H, trả lại bộ nhớ
