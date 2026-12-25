#pragma once
// BỘ ĐẾM SỐ THAO TÁC - chỉ phục vụ thí nghiệm, không ảnh hưởng tới thuật toán.

struct OpCount {
    long long inserts = 0;
    long long extract_mins = 0;
    long long decrease_keys = 0;
    long long unions = 0;
    long long links = 0;
    long long key_swaps = 0;
    long long comparisons = 0;   // chỉ đếm so sánh KHÓA, không đếm so sánh bậc
    long long union_steps = 0;   // số vòng lặp while trong UNION
};

extern OpCount op;               // trước mỗi lần chạy, đặt lại: op = OpCount();

// So sánh hai khóa, có đếm
inline bool less(double a, double b) {
    op.comparisons++;
    return a < b;
}
inline bool lessOrEqual(double a, double b) {
    op.comparisons++;
    return a <= b;
}
