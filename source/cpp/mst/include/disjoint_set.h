#pragma once
// TẬP RỜI NHAU (Disjoint Set Union): trả lời nhanh "hai drone đã nối với nhau chưa?"

#include <vector>

class DisjointSet {
public:
    explicit DisjointSet(int n);   // ban đầu mỗi phần tử là một tập

    int count() const;             // số tập hiện có
    int find(int x);               // phần tử đại diện của tập chứa x
    bool unite(int a, int b);      // gộp hai tập; trả về false nếu vốn đã cùng một tập

private:
    std::vector<int> parent;
    std::vector<int> rank;
    int num_sets;
};
