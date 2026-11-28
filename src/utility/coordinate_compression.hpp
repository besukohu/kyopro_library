#pragma once

#include <algorithm>
#include <cassert>
#include <vector>

// 座標圧縮
// original:besukohu

template <class S>
struct CoordinateCompression {
    std::vector<S> xs;
    void add(const S& x) { xs.push_back(x); }
    void build() {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    }
    int idx(const S& x) const {
        auto it = std::lower_bound(xs.begin(), xs.end(), x);
        assert(it != xs.end() && *it == x);
        return it - xs.begin();
    }
    int lower_bound(const S& x) const { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }
    int size() const { return xs.size(); }
    const S& operator[](int i) const { return xs[i]; }
};

// template struct coordinate_compression<long long>;
