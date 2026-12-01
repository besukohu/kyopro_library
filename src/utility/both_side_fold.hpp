#pragma once

#include <cstddef>
#include <type_traits>
#include <vector>

// 左右からの累積

template <class S, auto op, auto e, auto inv = nullptr>
struct BothSideFold {
    static_assert(std::is_invocable_r_v<S, decltype(op), S, S>, "broken op");
    static_assert(std::is_invocable_r_v<S, decltype(e)>, "broken e");
    static constexpr bool has_inv = !std::is_same_v<decltype(inv), std::nullptr_t>;

    int n;
    std::vector<S> L, R;
    BothSideFold(const std::vector<S>& a) : n(a.size()), L(n + 1, e()), R(n + 1, e()) {
        for (int i = 0; i < n; i++) L[i + 1] = op(L[i], a[i]);
        for (int i = n - 1; i >= 0; i--) R[i] = op(R[i + 1], a[i]);
    }
    S prefix(int r) const { return L[r]; }
    S suffix(int l) const { return R[l]; }
    // i 以外
    S except(int i) const { return op(L[i], R[i + 1]); }

    S fold(int l, int r) const {
        static_assert(has_inv, "fold(l, r) requires inv");
        static_assert(std::is_invocable_r_v<S, decltype(inv), S>, "broken inv");
        return op(inv(L[l]), L[r]);
    }
};

namespace bsf_detail {
template <class T>
T add(T a, T b) { return a + b; }
template <class T>
T zero() { return T(0); }
template <class T>
T neg(T a) { return -a; }
}  // namespace bsf_detail

template <class T>
using PrefixSum = BothSideFold<T, bsf_detail::add<T>, bsf_detail::zero<T>, bsf_detail::neg<T>>;