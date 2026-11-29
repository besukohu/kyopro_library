#pragma once

#include <numeric>
#include <utility>
#include <vector>

// UnionFind

struct UnionFind {
    int sz;
    std::vector<int> par, size_;

    explicit UnionFind(int node_size) : sz(node_size), par(sz), size_(sz, 1) {
        std::iota(par.begin(), par.end(), 0);
    }
    int find(int x) {
        if (par[x] == x)
            return x;
        else
            return par[x] = find(par[x]);
    }
    // f(root, child): child の成分が root の成分に吸収された直後に呼ばれる
    template <class F>
    bool unite(int x, int y, F&& f) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (size_[x] < size_[y]) std::swap(x, y);
        par[y] = x;
        size_[x] += size_[y];
        f(x, y);
        return true;
    }
    bool unite(int x, int y) {
        return unite(x, y, [](int, int) {});
    }
    int size(int x) {
        x = find(x);
        return size_[x];
    }
    bool same(int x, int y) { return find(x) == find(y); }
};