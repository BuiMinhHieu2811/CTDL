#include "disjoint_sets.h"

#include <utility>

DisjointSets makeSets(int n) {
    DisjointSets V;
    V.count = n;
    V.rank.assign(n, 0);
    for (int i = 0; i < n; i++) V.parent.push_back(i);
    return V;
}

int findSet(DisjointSets& V, int x) {
    if (V.parent[x] != x) V.parent[x] = findSet(V, V.parent[x]);   // nén đường đi: lần sau tìm nhanh hơn
    return V.parent[x];
}

int uniteSets(DisjointSets& V, int i, int j) {
    if (V.rank[i] < V.rank[j]) std::swap(i, j);                    // cây thấp gắn vào cây cao
    V.parent[j] = i;
    if (V.rank[i] == V.rank[j]) V.rank[i]++;
    V.count--;
    return i;
}

bool joinSets(DisjointSets& V, int x, int y) {
    int i = findSet(V, x), j = findSet(V, y);
    if (i == j) return false;
    uniteSets(V, i, j);
    return true;
}
