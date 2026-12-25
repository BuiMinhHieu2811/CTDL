#pragma once
// CÁC TẬP ĐỈNH RỜI NHAU V1, V2, ...: cho biết hai drone đã thuộc cùng một nhóm chưa.

#include <vector>

struct DisjointSets {
    std::vector<int> parent;
    std::vector<int> rank;
    int count = 0;                              // số tập hiện có
};

DisjointSets makeSets(int n);                   // n tập, tập thứ i chỉ có phần tử i
int findSet(DisjointSets& V, int x);            // số hiệu của tập chứa x
int uniteSets(DisjointSets& V, int i, int j);   // gộp tập i và tập j, trả về số hiệu của tập mới (i hoặc j)
bool joinSets(DisjointSets& V, int x, int y);   // gộp hai tập chứa x và y; trả về false nếu vốn cùng một tập
