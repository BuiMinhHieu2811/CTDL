#pragma once
// ĐỐNG FIBONACCI (Fibonacci Heap) - để so sánh với đống nhị thức.
//
// Ý tưởng: "lười" - INSERT và DECREASE-KEY chỉ đặt nút vào danh sách gốc, không sắp xếp gì;
// mọi việc dọn dẹp dồn vào EXTRACT-MIN (hàm consolidate).
// Các nút cùng cha nối thành vòng tròn hai chiều qua left / right.

struct FibonacciNode {
    double key;
    int id;
    int degree = 0;
    bool mark = false;                  // true: đã mất một con kể từ khi có cha
    FibonacciNode* parent = nullptr;
    FibonacciNode* child = nullptr;     // một con bất kỳ
    FibonacciNode* left = nullptr;
    FibonacciNode* right = nullptr;
};

struct FibonacciHeap {
    FibonacciNode* min = nullptr;       // gốc nhỏ nhất
};

FibonacciNode* fibonacciInsert(FibonacciHeap& H, double key, int id);           // O(1), trả về nút vừa chèn
FibonacciNode* fibonacciExtractMin(FibonacciHeap& H);                           // O(lg n) khấu hao
void fibonacciDecreaseKey(FibonacciHeap& H, FibonacciNode* x, double k);        // O(1) khấu hao
