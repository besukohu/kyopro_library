// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/predecessor_problem
#include <bits/stdc++.h>

using namespace std;
using ll = long long;

bool is_multi = false;

#include "src/data-structure/fenwick_tree.hpp"

void solve() {
    ll N, Q;
    string T;
    cin >> N >> Q >> T;
    vector<int> v(N);
    for (int i = 0; i < N; i++) v[i] = T[i] == '1';

    FenwickTree<int> bit(v);

    while (Q--) {
        ll TY, K;
        cin >> TY >> K;
        if (TY == 0) {
            bit.set(K, 1);
        } else if (TY == 1) {
            bit.set(K, 0);
        } else if (TY == 2) {
            cout << bit[K] << '\n';
        } else if (TY == 3) {
            ll res = bit.lower_bound_right(K, 1);
            cout << (res == N + 1 ? -1 : res - 1) << '\n';
        } else if (TY == 4) {
            ll res = bit.lower_bound_left(K + 1, 1);
            cout << (res == -1 ? -1 : res) << '\n';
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