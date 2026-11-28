#pragma once
#include <algorithm>
#include <iterator>
#include <optional>
#include <vector>

/*
平方分割による順序付き集合（重複なし）
各クエリO(√N) 定数倍は軽い
T には operator< だけを要求する（== や x+1 は使わない）

SortedSet<int> s(vector<int>{...});
s.insert(x); s.erase(x); s.contains(x);   // insert / erase は変化があれば true
s.kth(k);        // 小さい方から k 番目（0-indexed）、なければ nullopt
s.count_lt(x); s.count_le(x); s.count_ge(x); s.count_gt(x);  // x 未満 / 以下 / 以上 / より大きい 要素の個数
s.get_lt(x); s.get_le(x);  // x 未満 / 以下 で最大、なければ nullopt
s.get_ge(x); s.get_gt(x);  // x 以上 / より大きい で最小、なければ nullopt
*/
template <class T>
struct SortedSet {
    static constexpr int B = 1024;  // 2B を超えたら半分に割る
    std::vector<std::vector<T>> bk;
    int n = 0;

    SortedSet() = default;
    explicit SortedSet(std::vector<T> v) {
        std::sort(v.begin(), v.end());
        v.erase(std::unique(v.begin(), v.end(), [](const T& a, const T& b) { return !(a < b) && !(b < a); }), v.end());
        n = v.size();
        for (int i = 0; i < n; i += B) bk.emplace_back(v.begin() + i, v.begin() + std::min(n, i + B));
    }
    int size() const { return n; }

   private:
    // 末尾が x 以上の最初のバケット（なければ bk.size()）
    int bucket_ge(const T& x) const {
        return std::partition_point(bk.begin(), bk.end(), [&](auto& b) { return b.back() < x; }) - bk.begin();
    }
    // 末尾が x より大きい最初のバケット（なければ bk.size()）
    int bucket_gt(const T& x) const {
        return std::partition_point(bk.begin(), bk.end(), [&](auto& b) { return !(x < b.back()); }) - bk.begin();
    }

   public:
    bool contains(const T& x) const {
        int i = bucket_ge(x);
        if (i == (int)bk.size()) return false;
        auto& b = bk[i];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        return !(x < *it);  // *it >= x は保証されているので、x < *it でなければ等しい
    }
    // 新しく入ったら true
    bool insert(const T& x) {
        if (n == 0) {
            bk.push_back({x});
            n = 1;
            return true;
        }
        int i = std::min(bucket_ge(x), int(bk.size()) - 1);
        auto& b = bk[i];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        if (it != b.end() && !(x < *it)) return false;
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
        int i = bucket_ge(x);
        if (i == (int)bk.size()) return false;
        auto& b = bk[i];
        auto it = std::lower_bound(b.begin(), b.end(), x);
        if (x < *it) return false;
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
    int count_lt(const T& x) const {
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
    // x 以下の要素の個数
    int count_le(const T& x) const {
        int res = 0;
        for (auto& b : bk) {
            if (!(x < b.back())) {
                res += b.size();
                continue;
            }
            return res + int(std::upper_bound(b.begin(), b.end(), x) - b.begin());
        }
        return res;
    }
    int count_ge(const T& x) const { return n - count_lt(x); }  // x 以上の要素の個数
    int count_gt(const T& x) const { return n - count_le(x); }  // x より大きい要素の個数

    // x 未満で最大の要素
    std::optional<T> get_lt(const T& x) const {
        int i = bucket_ge(x);
        if (i < (int)bk.size()) {
            auto& b = bk[i];
            auto it = std::lower_bound(b.begin(), b.end(), x);
            if (it != b.begin()) return *std::prev(it);
        }
        if (i == 0) return std::nullopt;
        return bk[i - 1].back();
    }
    // x 以下で最大の要素
    std::optional<T> get_le(const T& x) const {
        int i = bucket_gt(x);
        if (i < (int)bk.size()) {
            auto& b = bk[i];
            auto it = std::upper_bound(b.begin(), b.end(), x);
            if (it != b.begin()) return *std::prev(it);
        }
        if (i == 0) return std::nullopt;
        return bk[i - 1].back();
    }
    // x 以上で最小の要素
    std::optional<T> get_ge(const T& x) const {
        int i = bucket_ge(x);
        if (i == (int)bk.size()) return std::nullopt;
        return *std::lower_bound(bk[i].begin(), bk[i].end(), x);
    }
    // x より大きい最小の要素
    std::optional<T> get_gt(const T& x) const {
        int i = bucket_gt(x);
        if (i == (int)bk.size()) return std::nullopt;
        return *std::upper_bound(bk[i].begin(), bk[i].end(), x);
    }
};
