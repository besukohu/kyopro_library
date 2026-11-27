#include <bits/stdc++.h>
using namespace std;
using ll = long long;

enum STT_ope {
    RAKE,
    COMPRESS,
    ADD_VERTEX
};

struct StaticTopTree {
    using i2 = array<ll, 2>;
    ll n;
    vector<STT_ope> ope;
    vector<ll> par_node, par_idx, comp_leaf, rake_leaf;
    vector<i2> chi;
    vector<vector<ll>> g;
    ll stt_root;

    StaticTopTree() {}
    StaticTopTree(ll n, const vector<vector<ll>>& G, ll root)
        : n(n) {
        g.resize(n);
        par_node.assign(n, -1);
        par_idx.assign(n, -1);
        ope.assign(n, STT_ope::ADD_VERTEX);
        comp_leaf.assign(n, -1);
        rake_leaf.assign(n, -1);
        chi.assign(n, {-1, -1});

        auto dfs = [&](auto self, ll now, ll p) -> ll {
            ll siz = 1, best = 0;
            for (auto& x : G[now]) {
                if (p == x) continue;
                g[now].push_back(x);
                ll res = self(self, x, now);
                siz += res;
                if (best < res) best = res, swap(g[now][0], g[now].back());
            }
            return siz;
        };
        dfs(dfs, root, -1);

        stt_root = build(root);
    }

   private:
    ll add_node(ll lch, ll rch, STT_ope o) {
        ll node = par_node.size();
        par_node.push_back(-1);
        par_idx.push_back(-1);
        chi.push_back({lch, rch});
        ope.push_back(o);
        par_node[lch] = node;
        par_idx[lch] = 0;
        par_node[rch] = node;
        par_idx[rch] = 1;
        return node;
    }

    ll build_rake(vector<ll>& nodes, int l, int r) {
        if (r - l == 1) return nodes[l];
        int m = (l + r) / 2;
        ll left = build_rake(nodes, l, m);
        ll right = build_rake(nodes, m, r);
        return add_node(left, right, STT_ope::RAKE);
    }

    ll build_compress(vector<ll>& nodes, int l, int r) {
        if (r - l == 1) return nodes[l];
        int m = (l + r) / 2;
        ll left = build_compress(nodes, l, m);
        ll right = build_compress(nodes, m, r);
        return add_node(left, right, STT_ope::COMPRESS);
    }

    ll make_add_vertex(ll vertex_node, ll rake_node) {
        if (rake_node == -1) {
            return vertex_node;
        }
        return add_node(vertex_node, rake_node, STT_ope::ADD_VERTEX);
    }

    ll build(ll v) {
        vector<ll> path(1, v);
        ll now = v;
        while (g[now].size()) {
            now = g[now][0];
            path.push_back(now);
        }

        vector<ll> comp;
        for (int i = 0; i < path.size(); i++) {
            ll k = path[i];

            vector<ll> rake;
            for (int j = 1; j < g[k].size(); j++) {
                rake.push_back(build(g[k][j]));
            }

            ll rake_node = -1;
            if (!rake.empty()) {
                rake_node = build_rake(rake, 0, rake.size());
            }

            comp.push_back(make_add_vertex(k, rake_node));
            comp_leaf[k] = comp.back();
        }

        ll res = build_compress(comp, 0, comp.size());
        rake_leaf[v] = res;
        return res;
    }
};

template <class S,
          S (*rake)(S, S),
          S (*compress)(S, S),
          S (*compress_rev)(S, S),
          S (*add_vertex)(S, S),
          S (*rake_e)(),
          S (*compress_e)()>
struct DynamicTreeDp {
    StaticTopTree STT;
    ll root;
    vector<S> dp, dprev;

    DynamicTreeDp() {}
    DynamicTreeDp(const vector<vector<ll>>& g, const vector<S>& a, ll root) : root(root) {
        STT = StaticTopTree(g.size(), g, root);
        ll sttn = STT.par_node.size();
        dp.resize(sttn);
        dprev.resize(sttn);

        for (int i = 0; i < g.size(); i++) {
            dp[i] = a[i];
            dprev[i] = a[i];
        }
        for (int i = g.size(); i < sttn; i++) {
            recompute(i);
        }
    }

    void set(ll v, S x) {
        dp[v] = x;
        dprev[v] = x;
        ll cur = STT.par_node[v];
        while (cur != -1) {
            recompute(cur);
            cur = STT.par_node[cur];
        }
    }

    S all_prod() { return dp[STT.stt_root]; }

    S all_prod(ll r) {
        if (r == root) return all_prod();
        return all_prod(STT.comp_leaf[r], -1);
    }

    S get_subtree(ll v) {
        ll now = STT.comp_leaf[v];
        S res = dp[now];
        while (STT.par_node[now] != -1 && STT.ope[STT.par_node[now]] == STT_ope::COMPRESS) {
            auto [lch, rch] = STT.chi[STT.par_node[now]];
            if (lch == now) {
                res = compress(res, dp[rch]);
            }
            now = STT.par_node[now];
        }
        return res;
    }

   private:
    void recompute(ll node) {
        auto [lc, rc] = STT.chi[node];
        switch (STT.ope[node]) {
            case STT_ope::COMPRESS:
                dp[node] = compress(dp[lc], dp[rc]);
                dprev[node] = compress_rev(dprev[lc], dprev[rc]);
                break;
            case STT_ope::RAKE:
                dp[node] = rake(dp[lc], dp[rc]);
                dprev[node] = dp[node];
                break;
            case STT_ope::ADD_VERTEX:
                dp[node] = add_vertex(dp[lc], dp[rc]);
                dprev[node] = dp[node];
                break;
        }
    }

    S all_prod(ll r, ll ban) {
        assert(STT.ope[r] == STT_ope::ADD_VERTEX);
        vector<S> rake_S;
        ll now = r;
        if (ban == -1) {
            if (STT.chi[now][1] != -1) {
                rake_S.push_back(dp[STT.chi[now][1]]);
            }
        } else {
            rake_S.push_back(get_rake_without(ban));
        }
        auto [b, t] = get_heavy_path_without(now);
        while (STT.par_node[now] != -1 && STT.ope[STT.par_node[now]] == STT_ope::COMPRESS) {
            now = STT.par_node[now];
        }
        ll par = now;
        while (STT.par_node[par] != -1 && STT.ope[STT.par_node[par]] == STT_ope::RAKE) {
            par = STT.par_node[par];
        }
        rake_S.push_back(b);
        if (STT.par_node[now] != -1) {
            rake_S.push_back(compress_rev(all_prod(STT.par_node[par], now), t));
        } else {
            rake_S.push_back(t);
        }
        S rake_res = rake_e();
        for (auto& x : rake_S) rake_res = rake(x, rake_res);

        ll self = (r < STT.n ? r : STT.chi[r][0]);
        return add_vertex(dp[self], rake_res);
    }

    array<S, 2> get_heavy_path_without(ll v) {
        assert(STT.ope[v] == STT_ope::ADD_VERTEX);
        array<S, 2> ret;
        {
            ll now = v;
            S res = compress_e();
            while (STT.par_node[now] != -1 && STT.ope[STT.par_node[now]] == STT_ope::COMPRESS) {
                auto [lch, rch] = STT.chi[STT.par_node[now]];
                if (lch == now) {
                    res = compress(res, dp[rch]);
                }
                now = STT.par_node[now];
            }
            ret[0] = res;
        }
        {
            ll now = v;
            S res = compress_e();
            while (STT.par_node[now] != -1 && STT.ope[STT.par_node[now]] == STT_ope::COMPRESS) {
                auto [lch, rch] = STT.chi[STT.par_node[now]];
                if (rch == now) {
                    res = compress_rev(dprev[lch], res);
                }
                now = STT.par_node[now];
            }
            ret[1] = res;
        }
        return ret;
    }

    S get_rake_without(ll v) {
        assert(STT.ope[v] == STT_ope::COMPRESS);

        ll now = v;
        S res = rake_e();
        while (STT.par_node[now] != -1 && STT.ope[STT.par_node[now]] == STT_ope::RAKE) {
            auto [lch, rch] = STT.chi[STT.par_node[now]];
            if (lch == now) {
                res = rake(dp[rch], res);
            } else {
                res = rake(dp[lch], res);
            }
            now = STT.par_node[now];
        }
        return res;
    }
};

#include <atcoder/modint>

using mint = atcoder::modint998244353;

struct S {
    mint ans, a, b, cnt;
};
S rake(S L, S R) { return {L.ans + R.ans, L.a, L.b, L.cnt + R.cnt}; }
S compress(S L, S R) { return {L.ans + L.a * R.ans + L.b * R.cnt, L.a * R.a, L.a * R.b + L.b, L.cnt + R.cnt}; }
S compress_rev(S L, S R) { return compress(R, L); }
S add_vertex(S L, S R) { return {L.ans + R.ans, L.a, L.b, L.cnt + R.cnt}; }
S rake_e() { return {0, 0, 0, 0}; }
S compress_e() { return {0, 1, 0, 0}; }
