// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/point_add_range_sum
#include <bits/stdc++.h>

using namespace std;
using ll = long long;

bool is_multi = false;

#include "src/data-structure/fenwick_tree.hpp"

void solve() {
    ll N, Q;
    cin >> N >> Q;
    vector<ll> A(N);
    for (auto& a : A) cin >> a;

    FenwickTree<ll> bit(A);

    while (Q--) {
        ll T;
        cin >> T;
        if (T == 0) {
            ll P, X;
            cin >> P >> X;
            bit.add(P, X);
        } else {
            ll L, R;
            cin >> L >> R;
            cout << bit.sum(L, R) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << fixed << setprecision(15);

    ll tests = 1;
    if (is_multi) {
        cin >> tests;
    }

    while (tests--) {
        solve();
    }

    return 0;
}