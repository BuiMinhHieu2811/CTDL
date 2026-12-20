#pragma once

#include <numeric>
#include <utility>
#include <vector>

namespace drone_mst {

// Disjoint Set Union (Union-Find) voi Path Compression + Union by Rank
// Phuc vu thuat toan MST-MERGEABLE-HEAP (Slide 38) va kiem tra lien thong/Kruskal
class DisjointSetUnion {
public:
    explicit DisjointSetUnion(int n = 0) { init(n); }

    void init(int n) {
        parent_.resize(n);
        rank_.assign(n, 0);
        std::iota(parent_.begin(), parent_.end(), 0);
        components_ = n;
    }

    int find(int x) {
        if (parent_[x] != x) {
            parent_[x] = find(parent_[x]);
        }
        return parent_[x];
    }

    // Tra ve true neu 2 tap khac nhau va da hop nhat; out_root la goc moi, out_absorbed la goc bi nuot
    bool unite(int a, int b, int* out_root = nullptr, int* out_absorbed = nullptr) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return false;
        if (rank_[ra] < rank_[rb]) {
            std::swap(ra, rb);
        }
        parent_[rb] = ra;
        if (rank_[ra] == rank_[rb]) {
            rank_[ra]++;
        }
        components_--;
        if (out_root) *out_root = ra;
        if (out_absorbed) *out_absorbed = rb;
        return true;
    }

    int components() const { return components_; }

private:
    std::vector<int> parent_;
    std::vector<int> rank_;
    int components_ = 0;
};

}  // namespace drone_mst
