#pragma once

#include <cassert>
#include <vector>

// フェニック木

template <class S>
struct FenwickTree {
    int n;
    std::vector<S> d;
    FenwickTree() : n(0) {}
    explicit FenwickTree(int n) : n(n), d(n, S{}) {}
    explicit FenwickTree(const std::vector<S>& a) : n(a.size()), d(a) {
        for (int i = 0; i < n; i++) {
            int j = i | (i + 1);
            if (j < n) d[j] += d[i];
        }
    }

    void add(int i, S x) {
        assert(0 <= i && i < n);
        for (; i < n; i |= i + 1) d[i] += x;
    }
    void set(int i, S x) {
        assert(0 <= i && i < n);
        add(i, x - (*this)[i]);
    }

    S sum(int r) const {
        assert(0 <= r && r <= n);
        S s{};
        for (; r > 0; r &= r - 1) s += d[r - 1];
        return s;
    }
    S sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return sum(r) - sum(l);
    }

    // sum(l,i)>=valとなる最小のiを求める（存在しない場合n+1）
    int lower_bound_right(int l, S val) const {
        assert(0 <= l && l <= n);
        if (val <= S{}) return l;
        val += sum(l);
        int r = 0;
        S s{};
        int k = 1;
        while (k * 2 <= n) k *= 2;
        for (; k > 0; k >>= 1) {
            if (r + k <= n && s + d[r + k - 1] < val) {
                r += k;
                s += d[r - 1];
            }
        }
        r++;
        return r;
    }

    // sum(i,r)>=valとなる最大のiを求める（存在しない場合-1）
    int lower_bound_left(int r, S val) const {
        assert(0 <= r && r <= n);
        if (val <= S{}) return r;
        // sum(i)<=sum(r)-valとなる最大のiを求める実装
        val = sum(r) - val;
        if (val < S{}) return -1;
        int l = 0;
        S s{};
        int k = 1;
        while (k * 2 <= n) k *= 2;
        for (; k > 0; k >>= 1) {
            if (l + k <= n && s + d[l + k - 1] <= val) {
                l += k;
                s += d[l - 1];
            }
        }
        return l;
    }

    int size() const { return n; }
    S operator[](int i) const { return sum(i, i + 1); }
};

// template struct FenwickTree<long long>;