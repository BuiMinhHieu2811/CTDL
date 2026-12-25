#pragma once
// Những thứ cả ba loại đống dùng chung.

#include <limits>

const double INF = std::numeric_limits<double>::infinity();

// Một phần tử lấy ra từ đống: khóa ưu tiên và mã số (mã drone hoặc số thứ tự cạnh)
struct Item {
    double key;
    int id;
};

// Bộ đếm số thao tác, chỉ phục vụ thí nghiệm, không ảnh hưởng tới thuật toán
struct OpCount {
    long long inserts = 0;
    long long extract_mins = 0;
    long long decrease_keys = 0;
    long long unions = 0;
    long long links = 0;
    long long key_swaps = 0;
    long long comparisons = 0;   // chỉ đếm so sánh KHÓA, không đếm so sánh bậc
    long long union_steps = 0;   // số vòng lặp while trong UNION
    int max_roots = 0;           // số cây nhiều nhất từng có trong danh sách gốc

    void add(const OpCount& other);   // cộng dồn từ bộ đếm khác
};
