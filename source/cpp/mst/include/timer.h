#pragma once
// Đồng hồ đo thời gian chạy, độ phân giải dưới 1 micro-giây.

class Timer {
public:
    Timer();              // bắt đầu tính giờ
    double ms() const;    // số mili-giây từ lúc tạo đồng hồ

private:
    long long start;
};
