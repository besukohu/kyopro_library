#pragma once

#include <numeric>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

// ポテンシャル付きUnionFind
// 群を要求(二項演算、単位元、逆元)
template <class S, auto op, auto e, auto inv>
struct PotentializedUnionFind {
    static_assert(std::is_invocable_r_v<S, decltype(op), S, S>, "broken op");
    static_assert(std::is_invocable_r_v<S, decltype(e)>, "broken e");
    static_assert(std::is_invocable_r_v<S, decltype(inv), S>, "broken inv");

    int sz;
    std::vector<int> par, size_;
    // 親とのポテンシャルの差
    std::vector<S> w;

    explicit PotentializedUnionFind(int node_size) : sz(node_size), par(sz), size_(sz, 1), w(sz, e()) {
        std::iota(par.begin(), par.end(), 0);
    }
    int find(int x) {
        if (par[x] == x)
            return x;
        int root = find(par[x]);
        w[x] = op(w[par[x]], w[x]);
        return par[x] = root;
    }
    // pot[x]==op(pot[y],d)を制約に追加
    bool unite(int x, int y, S d) {
        d = op(op(weight(x), inv(d)), inv(weight(y)));
        x = find(x), y = find(y);
        if (x == y) return d == e();
        if (size_[x] < size_[y]) std::swap(x, y), d = inv(d);
        par[y] = x;
        size_[x] += size_[y];
        w[y] = d;
        return true;
    }
    // pot[x]==op(pot[y],d)なるdが一意に定まるか
    std::optional<S> diff(int x, int y) {
        if (!same(x, y)) return std::nullopt;
        return op(inv(weight(y)), weight(x));
    }
    int size(int x) {
        x = find(x);
        return size_[x];
    }
    bool same(int x, int y) { return find(x) == find(y); }

   private:
    // 根からのポテンシャル
    S weight(int x) {
        find(x);
        return w[x];
    }
};