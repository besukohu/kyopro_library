// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/double_ended_priority_queue
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "src/data-structure/sorted_multiset.hpp"

bool is_multi = false;

void solve() {
    ll N, Q;
    cin >> N >> Q;
    vector<ll> S(N);
    for (auto& x : S) cin >> x;

    SortedMultiset<ll> sh(S);
    while (Q--) {
        ll T;
        cin >> T;
        if (T == 0) {
            ll X;
            cin >> X;
            sh.insert(X);
        } else if (T == 1) {
            cout << *sh.kth(0) << '\n';
            sh.erase(*sh.kth(0));
        } else {
            cout << *sh.kth(sh.size() - 1) << '\n';
            sh.erase(*sh.kth(sh.size() - 1));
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
