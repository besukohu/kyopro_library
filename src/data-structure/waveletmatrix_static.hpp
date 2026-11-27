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

struct WaveletMatrix {
    using ull = uint64_t;
    ll siz, height;
    vector<BitVector> dir;

    WaveletMatrix(vector<ll> a, ll height = 32) : height(height) {
        siz = a.size();
        dir.assign(height, BitVector(siz));
        for (int i = height - 1; i >= 0; i--) {
            vector<ll> nxt_a_l, nxt_a_r;
            for (int j = 0; j < siz; j++) {
                if ((1LL << i) & a[j]) {
                    nxt_a_r.push_back(a[j]);
                    dir[i].set(j);
                } else {
                    nxt_a_l.push_back(a[j]);
                }
            }
            dir[i].build();

            vector<ll> nxt_a;
            for (auto& x : nxt_a_l) nxt_a.emplace_back(x);
            for (auto& x : nxt_a_r) nxt_a.emplace_back(x);

            swap(nxt_a, a);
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

    ll kth_smallest(ll l, ll r, ll k) {
        ll nowh = height - 1;
        ll sum = 0;
        ll ans = 0;
        while (nowh != -1) {
            auto [pl, pr, ql, qr] = get_next_range(nowh, l, r);
            ll pdiff = pr - pl;
            ll qdiff = qr - ql;
            if (sum + pdiff <= k) {
                sum += pdiff;
                ans += 1LL << nowh;
                l = ql;
                r = qr;
            } else {
                l = pl;
                r = pr;
            }
            nowh--;
        }
        return ans;
    }
};