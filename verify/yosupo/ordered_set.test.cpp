// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/ordered_set
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "src/data-structure/sorted_set.hpp"

bool is_multi = false;

void solve() {
    ll N, Q;
    cin >> N >> Q;
    vector<ll> A(N);
    for (auto& x : A) cin >> x;

    SortedSet<ll> sh(A);
    while (Q--) {
        ll T, X;
        cin >> T >> X;
        if (T == 0) {
            sh.insert(X);
        } else if (T == 1) {
            sh.erase(X);
        } else if (T == 2) {
            auto r = sh.kth(X - 1);
            cout << (r ? *r : -1) << '\n';
        } else if (T == 3) {
            cout << sh.count_le(X) << '\n';
        } else if (T == 4) {
            auto r = sh.get_le(X);
            cout << (r ? *r : -1) << '\n';
        } else {
            auto r = sh.get_ge(X);
            cout << (r ? *r : -1) << '\n';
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
