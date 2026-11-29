// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/unionfind
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "src/data-structure/union_find.hpp"

bool is_multi = false;

void solve() {
    ll N, Q;
    cin >> N >> Q;
    UnionFind uf(N);

    while (Q--) {
        ll T, U, V;
        cin >> T >> U >> V;
        if (T == 0) {
            uf.unite(U, V);
        } else {
            cout << uf.same(U, V) << '\n';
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
