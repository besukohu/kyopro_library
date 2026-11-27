// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/associative_array
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool is_multi = false;

void solve() {
    ll Q;
    cin >> Q;
    unordered_map<ll, ll> mp;
    while (Q--) {
        ll T;
        cin >> T;
        if (T == 0) {
            ll K, V;
            cin >> K >> V;
            mp[K] = V;
        } else {
            ll K;
            cin >> K;
            if (mp.contains(K)) {
                cout << mp[K] << endl;
            } else {
                cout << 0 << endl;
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