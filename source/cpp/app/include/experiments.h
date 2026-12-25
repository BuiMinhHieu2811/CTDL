#pragma once
// CÁC THÍ NGHIỆM trong Phần III và IV của báo cáo.

#include <string>

// Chạy toàn bộ thí nghiệm, mỗi thí nghiệm ghi ra một file CSV trong thư mục out
void runAllExperiments(const std::string& out);

// Chỉ chạy lại Bảng 4.2 (pin trên 5 đội hình)
void experimentBatteryFormations(const std::string& out);
