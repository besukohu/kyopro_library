#pragma once
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct BitVector {
    using ull = uint64_t;
    ll siz;
    vector<ull> sum, a;

    BitVector(ll n) {
        siz = n / 64 + 2;
        sum.assign(siz, 0);
        a.assign(siz, 0);
    };
    void set(ll i) {
        a[i / 64] |= 1ULL << (i & 63);
    }
    bool get(ll i) {
        return (a[i / 64] & (1ULL << (i & 63))) > 0;
    }
    void build() {
        for (int i = 0; i + 1 < siz; i++) {
            sum[i + 1] = sum[i] + popcount(a[i]);
        }
    }
    // [0,i)
    ll rank1(ll i) {
        return sum[i / 64] + popcount(a[i / 64] & ((1ULL << (i & 63)) - 1));
    }
    ll rank0(ll i) {
        return i - rank1(i);
    }
    //[l,r)
    ll rank1(ll l, ll r) {
        return rank1(r) - rank1(l);
    }
    ll rank0(ll l, ll r) {
        return rank0(r) - rank0(l);
    }
};

struct BIT {
    vector<ll> a;
    BIT(ll n) : a(n + 1) {}
    void add(ll i, ll x) {  // A[i] += x
        i++;
        while (i < a.size())
            a[i] += x, i += i & -i;
    }
    ll sum(ll r) {
        ll s = 0;
        while (r)
            s += a[r], r -= r & -r;
        return s;
    }
    ll sum(ll l, ll r) {  // sum of A[l, r)
        return sum(r) - sum(l);
    }
    // sum[0, idx) >= x なる最小の idx(sum[0, n) < x なら n+1)
    ll sum_lower_bound(ll x) {
        if (x <= 0)
            return 0;
        ll res = 0, len = 1;
        while (2 * len <= a.size())
            len *= 2;
        for (; len >= 1; len /= 2) {
            if (res + len < a.size() && a[res + len] < x) {
                res += len;
                x -= a[res];
            }
        }
        return res + 1;
    }
};

struct OfflineDynamicWaveletMatrix {
    using ull = uint64_t;
    ll siz, height;
    vector<BitVector> dir;

    vector<BIT> cnt;
    // united_aはa[0]としてあり得る値を連結したもの->a[1]としてあり得る値を...とする
    OfflineDynamicWaveletMatrix(vector<ll> united_a, ll height = 32) : height(height) {
        siz = united_a.size();
        dir.assign(height, BitVector(siz));
        cnt.assign(height, BIT(siz));
        for (int i = height - 1; i >= 0; i--) {
            vector<ll> nxt_a_l, nxt_a_r;
            for (int j = 0; j < siz; j++) {
                if ((1LL << i) & united_a[j]) {
                    nxt_a_r.push_back(united_a[j]);
                    dir[i].set(j);
                } else {
                    nxt_a_l.push_back(united_a[j]);
                }
            }
            dir[i].build();

            vector<ll> nxt_a;
            for (auto& x : nxt_a_l) nxt_a.emplace_back(x);
            for (auto& x : nxt_a_r) nxt_a.emplace_back(x);

            swap(nxt_a, united_a);
        }
    };

    // [l,r)->[ret[0],ret[1]),[ret[2],ret[3]);
    array<ll, 4> get_next_range(ll h, ll l, ll r) {
        ll a0 = dir[h].rank0(l);
        ll a1 = dir[h].rank1(l);
        ll b0 = dir[h].rank0(r);
        ll b1 = dir[h].rank1(r);
        ll c0 = dir[h].rank0(siz);
        return {a0, b0, c0 + a1, c0 + b1};
    }
    ll get_next(ll h, ll idx) {
        if (dir[h].get(idx) == 0) {
            return dir[h].rank0(idx);
        } else {
            return dir[h].rank0(siz) + dir[h].rank1(idx);
        }
    }

    void insert(ll idx) {
        ll nowh = height - 1;
        while (nowh != -1) {
            idx = get_next(nowh, idx);
            cnt[nowh].add(idx, 1);
            nowh--;
        }
    }
    void erase(ll idx) {
        ll nowh = height - 1;
        while (nowh != -1) {
            idx = get_next(nowh, idx);
            cnt[nowh].add(idx, -1);
            nowh--;
        }
    }
};