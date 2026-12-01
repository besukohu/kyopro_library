// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/unionfind_with_potential
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "src/data-structure/union_find_with_potential.hpp"

bool is_multi = false;
ll mod = 998244353;

void solve() {
    ll N, Q;
    cin >> N >> Q;
    auto op = [](ll x, ll y) {
        return (x + y) % mod;
    };
    auto e = []() {
        return 0;
    };
    auto inv = [](ll x) {
        return (mod - x) % mod;
    };
    UnionFindWithPotential<ll, op, e, inv> uf(N);

    while (Q--) {
        ll T, U, V;
        cin >> T >> U >> V;
        if (T == 0) {
            ll X;
            cin >> X;
            cout << uf.unite(U, V, X) << '\n';
        } else {
            auto res = uf.diff(U, V);
            cout << (res ? *res : -1) << '\n';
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
