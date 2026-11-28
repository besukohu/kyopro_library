// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/associative_array
#include <bits/stdc++.h>

#include "src/utility/coordinate_compression.hpp"
using namespace std;
using ll = long long;
using i3 = array<ll, 3>;

bool is_multi = false;

void solve() {
    CoordinateCompression<ll> za;

    ll Q;
    cin >> Q;
    vector<i3> query(Q);
    for (auto& x : query) {
        cin >> x[0];
        if (x[0] == 0) {
            cin >> x[1] >> x[2];
        } else {
            cin >> x[1];
        }
        za.add(x[1]);
    }

    za.build();

    vector<ll> ans(za.size(), 0);

    for (auto& x : query) {
        if (x[0] == 0) {
            ans[za.idx(x[1])] = x[2];
        } else {
            cout << ans[za.idx(x[1])] << endl;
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