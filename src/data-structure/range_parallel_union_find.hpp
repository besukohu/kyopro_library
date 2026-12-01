#pragma once

#include <array>
#include <bit>
#include <cassert>
#include <vector>

#include "src/data-structure/union_find.hpp"

// RangeParallelUnionFind
// unite(x,y,k) 0<=i<kに対してunite(x+i,y+i)する

struct RangeParallelUnionFind {
    int sz;
    std::vector<UnionFind> uf;
    std::vector<std::array<int, 3>> st;

    explicit RangeParallelUnionFind(int node_size) : sz(node_size), uf(std::bit_width((unsigned)sz), UnionFind(sz)) {}

    int find(int x) {
        return uf[0].find(x);
    }
    // f(root, child): child の成分が root の成分に吸収された直後に呼ばれる
    template <class F>
    void unite(int x, int y, int k, F&& f) {
        if (k <= 0) return;
        assert(0 <= x && x + k <= sz && 0 <= y && y + k <= sz);
        int wid = std::bit_width((unsigned)k) - 1;
        st.push_back({x, y, wid});
        if (wid)
            st.push_back({x + k - (1 << wid), y + k - (1 << wid), wid});
        while (st.size()) {
            auto [a, b, w] = st.back();
            st.pop_back();
            if (w == 0) {
                uf[w].unite(a, b, f);
            } else {
                if (uf[w].unite(a, b)) {
                    st.push_back({a, b, w - 1});
                    st.push_back({a + (1 << (w - 1)), b + (1 << (w - 1)), w - 1});
                }
            }
        }
    }
    void unite(int x, int y, int k) {
        unite(x, y, k, [](int, int) {});
    }
    int size(int x) { return uf[0].size(x); }
    bool same(int x, int y) { return uf[0].same(x, y); }
};