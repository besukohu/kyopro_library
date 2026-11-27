// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/aplusb
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

bool is_multi = false;

ll mod = 998244353;

void solve() {
    ll A, B;
    cin >> A >> B;
    cout << A + B << endl;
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
