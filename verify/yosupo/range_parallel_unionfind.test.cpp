// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/range_parallel_unionfind
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "src/data-structure/range_parallel_union_find.hpp"

bool is_multi = false;
ll mod = 998244353;

void solve() {
    ll N, Q;
    cin >> N >> Q;
    vector<ll> X(N);
    ll ans = 0;
    for (auto& x : X) cin >> x;

    RangeParallelUnionFind uf(N);

    while (Q--) {
        ll K, A, B;
        cin >> K >> A >> B;
        auto f = [&](int r, int c) {
            ans += X[r] * X[c];
            ans %= mod;
            X[r] += X[c];
            X[r] %= mod;
        };
        uf.unite(A, B, K, f);
        cout << ans << '\n';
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
