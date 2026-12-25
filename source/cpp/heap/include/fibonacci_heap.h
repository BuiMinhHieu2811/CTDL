#pragma once
// ĐỐNG FIBONACCI (Fibonacci Heap) - dùng để so sánh với đống nhị thức.
//
// Ý tưởng: "lười" - INSERT và DECREASE-KEY chỉ đặt nút vào danh sách gốc, không sắp xếp gì;
// mọi việc dọn dẹp dồn vào EXTRACT-MIN (hàm consolidate).
// Các nút cùng cha nối thành vòng tròn hai chiều qua left / right.

#include <vector>

#include "heap_common.h"

struct FibonacciNode {
    double key;
    int id;
    int degree = 0;
    bool mark = false;                  // true: đã mất một con kể từ khi có cha
    FibonacciNode* parent = nullptr;
    FibonacciNode* child = nullptr;     // một con bất kỳ
    FibonacciNode* left = this;
    FibonacciNode* right = this;

    FibonacciNode(double key, int id) : key(key), id(id) {}
};

class FibonacciHeap {
public:
    OpCount count;

    explicit FibonacciHeap(int n = 0);
    ~FibonacciHeap();
    FibonacciHeap(const FibonacciHeap&) = delete;
    FibonacciHeap& operator=(const FibonacciHeap&) = delete;

    bool empty() const;
    void insert(double key, int id);           // O(1)
    Item extractMin();                         // O(lg n) khấu hao
    void decreaseKey(int id, double new_key);  // O(1) khấu hao

private:
    FibonacciNode* min = nullptr;              // gốc nhỏ nhất
    std::vector<FibonacciNode*> node_ptr;      // node_ptr[id] = nút chứa id

    // Thao tác trên vòng tròn hai chiều
    static void putAfter(FibonacciNode* a, FibonacciNode* x);
    static void takeOut(FibonacciNode* x);
    static std::vector<FibonacciNode*> circleToList(FibonacciNode* start);

    void addRoot(FibonacciNode* x);
    void consolidate();
    void makeChild(FibonacciNode* y, FibonacciNode* x);
    void cut(FibonacciNode* x);
    void cascadingCut(FibonacciNode* y);
    static void deleteCircle(FibonacciNode* start);
};
