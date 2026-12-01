// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_range_sum
#include <bits/stdc++.h>

using namespace std;
using ll = long long;

#include "src/utility/both_side_fold.hpp"

bool is_multi = false;
ll mod = 998244353;

void solve() {
    ll N, Q;
    cin >> N >> Q;
    vector<ll> A(N);
    for (auto& a : A) cin >> a;

    PrefixSum<ll> sum(A);

    while (Q--) {
        ll L, R;
        cin >> L >> R;
        cout << sum.fold(L, R) << '\n';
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
