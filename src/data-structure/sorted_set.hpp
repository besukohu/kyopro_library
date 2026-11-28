#pragma once
#include <algorithm>
#include <iterator>
#include <optional>
#include <vector>

/*
平方分割による順序付き集合（重複なし）
各クエリO(√N) 定数倍は軽い

SortedSet<int> s(vector<int>{...});
s.insert(x); s.erase(x); s.contains(x);   // insert / erase は変化があれば true
s.kth(k);        // 小さい方から k 番目（0-indexed）、なければ nullopt
s.count_less(x); // x 未満の個数
s.ge(x);         // x 以上で最小、なければ nullopt
s.le(x);         // x 以下で最大、なければ nullopt
*/
template <class T>
struct SortedSet {
    static constexpr int B = 1024;  // 2B を超えたら半分に割る
    std::vector<std::vector<T>> bk;
    int n = 0;

    SortedSet() = default;
    explicit SortedSet(std::vector<T> v) {
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end()), v.end());
        n = v.size();
        for (int i = 0; i < n; i += B) bk.emplace_back(v.begin() + i, v.begin() + std::min(n, i + B));
    }
    int size() const { return n; }

    // x 以上の要素を含みうる最初のバケット（なければ最後のバケット）
    int find_bucket(const T& x) const {
        int i = std::partition_point(bk.begin(), bk.end(), [&](auto& b) { return b.back() < x; }) - bk.begin();
        return std::min(i, int(bk.size()) - 1);
    }
    bool contains(const T& x) const {
        if (n == 0) return false;
        auto& b = bk[find_bucket(x)];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        return it != b.end() && *it == x;
    }
    // 新しく入ったら true
    bool insert(const T& x) {
        if (n == 0) {
            bk.push_back({x});
            n = 1;
            return true;
        }
        int i = find_bucket(x);
        auto& b = bk[i];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        if (it != b.end() && *it == x) return false;
        b.insert(it, x);
        n++;
        if ((int)b.size() > 2 * B) {
            std::vector<T> right(b.begin() + B, b.end());
            b.resize(B);
            bk.insert(bk.begin() + i + 1, std::move(right));
        }
        return true;
    }
    // 消したら true
    bool erase(const T& x) {
        if (n == 0) return false;
        int i = find_bucket(x);
        auto& b = bk[i];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        if (it == b.end() || *it != x) return false;
        b.erase(it);
        n--;
        if (b.empty()) bk.erase(bk.begin() + i);
        return true;
    }
    // 小さい方から k 番目（0-indexed）。範囲外なら nullopt
    std::optional<T> kth(int k) const {
        if (k < 0 || k >= n) return std::nullopt;
        for (auto& b : bk) {
            if (k < (int)b.size()) return b[k];
            k -= b.size();
        }
        return std::nullopt;
    }
    // x 未満の要素の個数
    int count_less(const T& x) const {
        int res = 0;
        for (auto& b : bk) {
            if (b.back() < x) {
                res += b.size();
                continue;
            }
            return res + int(std::lower_bound(b.begin(), b.end(), x) - b.begin());
        }
        return res;
    }
    // x 以上で最小の要素
    std::optional<T> ge(const T& x) const {
        if (n == 0) return std::nullopt;
        auto& b = bk[find_bucket(x)];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        if (it == b.end()) return std::nullopt;
        return *it;
    }
    // x 以下で最大の要素
    std::optional<T> le(const T& x) const {
        if (n == 0) return std::nullopt;
        int i = find_bucket(x);
        auto& b = bk[i];
        auto it = std::upper_bound(b.begin(), b.end(), x);
        if (it != b.begin()) return *std::prev(it);
        if (i == 0) return std::nullopt;
        return bk[i - 1].back();
    }
};
