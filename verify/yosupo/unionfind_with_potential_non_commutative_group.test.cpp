// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/unionfind_with_potential_non_commutative_group
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "src/data-structure/union_find_with_potential.hpp"

bool is_multi = false;
ll mod = 998244353;

void solve() {
    ll N, Q;
    cin >> N >> Q;
    using i4 = array<ll, 4>;
    auto op = [](i4 x, i4 y) -> i4 {
        return {
            (x[0] * y[0] + x[1] * y[2]) % mod,
            (x[0] * y[1] + x[1] * y[3]) % mod,
            (x[2] * y[0] + x[3] * y[2]) % mod,
            (x[2] * y[1] + x[3] * y[3]) % mod};
    };
    auto e = []() -> i4 {
        return {1, 0, 0, 1};
    };
    auto inv = [](i4 x) -> i4 {
        return {x[3], (mod - x[1]) % mod, (mod - x[2]) % mod, x[0]};
    };
    UnionFindWithPotential<i4, op, e, inv> uf(N);

    while (Q--) {
        ll T, U, V;
        cin >> T >> U >> V;
        if (T == 0) {
            i4 X;
            cin >> X[0] >> X[1] >> X[2] >> X[3];
            cout << uf.unite(U, V, X) << '\n';
        } else {
            auto res = uf.diff(U, V);
            if (!res) {
                cout << -1 << '\n';
            } else {
                for (auto& x : *res)
                    cout << x << ' ';
                cout << '\n';
            }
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
