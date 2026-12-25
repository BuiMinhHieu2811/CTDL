#include "disjoint_set.h"

#include <utility>

DisjointSet::DisjointSet(int n) : parent(n), rank(n, 0), num_sets(n) {
    for (int i = 0; i < n; i++) parent[i] = i;   // ban đầu mỗi phần tử là một tập
}

// Số tập hiện có
int DisjointSet::count() const { return num_sets; }

// Phần tử đại diện của tập chứa x (nén đường đi: lần sau tìm nhanh hơn)
int DisjointSet::find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

// Gộp hai tập chứa a và b. Trả về false nếu chúng vốn đã cùng một tập.
bool DisjointSet::unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return false;
    if (rank[a] < rank[b]) std::swap(a, b);   // cây thấp gắn vào cây cao
    parent[b] = a;
    if (rank[a] == rank[b]) rank[a]++;
    num_sets--;
    return true;
}
