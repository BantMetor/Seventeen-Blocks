#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353, LOG = 16;
int n, q;
struct F {
    int x;
    F(int x = 0) : x(x) {}
    F operator+(F b) const {
        int v = x + b.x;
        return v >= MOD ? v - MOD : v;
    }
    F operator-(F b) const {
        int v = x - b.x;
        return v < 0 ? v + MOD : v;
    }
    F operator*(F b) const { return 1LL * x * b.x % MOD; }
    void operator+=(F b) { *this = *this + b; }
    void operator-=(F b) { *this = *this - b; }
    F inv() const {
        F a = *this, r = 1;
        for (int i = MOD - 2; i; i >>= 1, a = a * a)
            if (i & 1)
                r = r * a;
        return r;
    }
};
using V = vector<F>;
using Matrix = vector<V>;
using I = vector<int>;
struct Tree {
    vector<I> adj;
    vector<array<int, LOG>> up;
    I p, tin, tout, ord;
    V val, len, d;
    set<int> zeros;
    F prod = 1;
    void assign(int i, F v) {
        if (val[i].x)
            prod = prod * len[i];
        else
            zeros.erase(i);
        val[i] = v;
        if (v.x)
            prod = prod * v, len[i] = v.inv();
        else
            zeros.insert(i), len[i] = 0;
    }
    void read() {
        p.resize(n + 1);
        tin.resize(n + 1);
        tout.resize(n + 1);
        up.resize(n + 1);
        adj.resize(n + 1);
        d.resize(n + 1);
        val.assign(n + 1, 1);
        len.assign(n + 1, 1);
        for (int i = 2, x; i <= n; i++) {
            cin >> p[i] >> x;
            assign(i, x);
            adj[p[i]].push_back(i);
            adj[i].push_back(p[i]);
            up[i][0] = p[i];
            for (int j = 1; j < LOG; j++)
                up[i][j] = up[up[i][j - 1]][j - 1];
        }
        I st{1};
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            tin[u] = ord.size();
            ord.push_back(u);
            for (int v : adj[u])
                if (v != p[u])
                    st.push_back(v);
        }
        for (int i = n; i >= 1; i--) {
            tout[i] = max(tout[i], tin[i] + 1);
            tout[p[i]] = max(tout[p[i]], tout[i]);
        }
    }
    bool in(int u, int v) const { return tin[u] <= tin[v] && tin[v] < tout[u]; }
    int lca(int u, int v) const {
        if (in(u, v))
            return u;
        if (in(v, u))
            return v;
        for (int j = LOG - 1; j >= 0; j--) {
            int z = up[u][j];
            if (z && !in(z, v))
                u = z;
        }
        return p[u];
    }
    void reset() {
        for (int i = 2; i <= n; i++)
            d[i] = d[p[i]] + len[i];
    }
} t[2];

// For cut tree X and distance tree Y, cache a signed centroid group of Y
// as a virtual tree of X. Auxiliary LCAs carry zero mass.
struct Node {
    int u, parent, meet;
};
struct Group {
    int center, sign;
    vector<Node> v;
};
struct Index {
    vector<Group> groups;
    I sz, par, dead, mark;
    Tree *X, *Y;
    I collect(int root, int ban) {
        I vs{root};
        par[root] = ban;
        for (int i = 0; i < (int)vs.size(); i++) {
            int u = vs[i];
            sz[u] = 1;
            for (int v : Y->adj[u])
                if (!dead[v] && v != par[u])
                    par[v] = u, vs.push_back(v);
        }
        for (int i = int(vs.size()) - 1; i > 0; i--)
            sz[par[vs[i]]] += sz[vs[i]];
        return vs;
    }
    void add(I vs, int c, int sign) {
        if (vs.size() < 2)
            return;
        auto cmp = [&](int a, int b) { return X->tin[a] < X->tin[b]; };
        sort(vs.begin(), vs.end(), cmp);
        for (int u : vs)
            mark[u] = 1;
        int m = vs.size();
        for (int i = 1; i < m; i++)
            vs.push_back(X->lca(vs[i - 1], vs[i]));
        sort(vs.begin(), vs.end(), cmp);
        vs.erase(unique(vs.begin(), vs.end()), vs.end());
        Group g{c, sign, {}};
        g.v.reserve(vs.size());
        I stack;
        for (int u : vs) {
            while (!stack.empty() && !X->in(g.v[stack.back()].u, u))
                stack.pop_back();
            g.v.push_back({u, stack.empty() ? -1 : stack.back(), mark[u] ? Y->lca(c, u) : 0});
            mark[u] = 0;
            stack.push_back(g.v.size() - 1);
        }
        groups.push_back(move(g));
    }
    void split(int root) {
        I vs = collect(root, 0);
        int m = vs.size(), c = root;
        for (int u : vs) {
            int mx = m - sz[u];
            for (int v : Y->adj[u])
                if (!dead[v] && par[v] == u)
                    mx = max(mx, sz[v]);
            if (mx * 2 <= m) {
                c = u;
                break;
            }
        }
        add(move(vs), c, 1);
        dead[c] = 1;
        for (int v : Y->adj[c])
            if (!dead[v]) {
                add(collect(v, c), c, -1);
                split(v);
            }
    }
    void init(Tree &x, Tree &y) {
        X = &x;
        Y = &y;
        sz.resize(n + 1);
        par = dead = mark = sz;
        split(1);
    }
} idx[2];
struct Pair {
    F w, r;
    Pair operator+(Pair b) const { return {w + b.w, r + b.r}; }
    Pair operator-(Pair b) const { return {w - b.w, r - b.r}; }
    Pair times(F d) const { return {w * d, r * d}; }
    F eval(F d) const { return r + w * d; }
};
struct Op {
    int type, i, x;
};
struct Batch {
    Tree *x;
    I cut{0}, owner, parent{0};
    V base, b, H;
    Matrix A;
    Matrix dist;
    vector<vector<unsigned char>> inside;
    F alpha;
    void init(Tree &tree, I edges, const I &dirty) {
        x = &tree;
        owner.assign(n + 1, 0);
        for (int z : x->zeros)
            if (!binary_search(edges.begin(), edges.end(), z)) {
                edges.push_back(z);
                break;
            }
        // Input requires parent numbers to be smaller than child numbers.
        sort(edges.begin(), edges.end());
        for (int v : edges) {
            owner[v] = cut.size();
            cut.push_back(v);
            parent.push_back(0);
        }
        for (int i = 2; i <= n; i++)
            if (!owner[i])
                owner[i] = owner[x->p[i]];
            else
                parent[owner[i]] = owner[x->p[i]];
        base = x->len;
        b.resize(cut.size());

        H.resize(n + 1);
        A.assign(cut.size(), V(dirty.size()));
        int m = dirty.size();
        dist.assign(m, V(m));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < i; j++) {
                int u = dirty[i], v = dirty[j], z = x->lca(u, v);
                dist[i][j] = dist[j][i] = x->d[u] + x->d[v] - x->d[z] - x->d[z];
            }
        inside.assign(cut.size(), vector<unsigned char>(m));
        for (int e = 1; e < (int)cut.size(); e++)
            for (int i = 0; i < m; i++)
                inside[e][i] = x->in(cut[e], dirty[i]);
    }
    void refresh() {
        alpha = x->zeros.empty();
        for (int e = 1; e < (int)cut.size(); e++) {
            int u = cut[e];
            b[e] = alpha.x ? x->len[u] - base[u] : F(u == *x->zeros.begin());
        }
    }
    // Differentiate H with respect to vertex weight, then update its derivative.
    void change(int i, F diff, const V &other) {
        V row(other);
        for (F &v : row)
            v = v * diff;
        for (int e = 1; e < (int)cut.size(); e++) {
            H[cut[e]] += diff * A[e][i];
            const auto &side = inside[e];
            for (int j = 0; j < (int)row.size(); j++)
                if (side[i] != side[j])
                    A[e][j] += row[j];
        }
    }
    // H[e] = sum over separated pairs of w_i w_j D_Y(i,j).
    // A[e,i] = sum over j opposite i of w_j D_Y(i,j).
    void build(Index &index, const V &w, const I &id, V *pot) {
        Tree &y = *index.Y;
        vector<Pair> sub(2 * n + 2), pref(2 * n + 2), dp(2 * n + 2);
        V radius(2 * n + 2);
        I active;
        for (auto &g : index.groups) {
            auto &v = g.v;
            int m = v.size();
            F sign = g.sign == 1 ? 1 : MOD - 1;
            active.clear();
            Pair root{};
            for (int i = 0; i < m; i++) {
                auto [u, p, z] = v[i];
                F r = y.d[u] + y.d[g.center] - y.d[z] - y.d[z];
                radius[i] = r;
                F mass = z ? w[u] : F();
                sub[i] = {mass, mass * r};
                pref[i + 1] = pref[i] + sub[i];
                if (pot)
                    root = root + sub[i].times(x->d[u] - x->d[v[0].u]);
                if (z && id[u] >= 0)
                    active.push_back(i);
            }
            Pair total = pref[m];
            for (int i = m - 1; i > 0; i--) {
                int u = v[i].u, p = v[i].parent, h = v[p].u;
                Pair a = sub[i], c = total - a;
                F contribution = sign * (a.w * c.r + a.r * c.w);
                H[u] += contribution;
                H[h] -= contribution;
                sub[p] = sub[p] + a;
            }
            if (pot) {
                dp[0] = root;
                for (int i = 0; i < m; i++) {
                    int u = v[i].u, p = v[i].parent;
                    if (i)
                        dp[i] = dp[p] + (total - sub[i] - sub[i]).times(x->d[u] - x->d[v[p].u]);
                    if (v[i].meet && id[u] >= 0)
                        (*pot)[id[u]] += sign * dp[i].eval(radius[i]);
                }
            }
            if (active.empty())
                continue;
            auto rank = [&](int key) {
                return lower_bound(v.begin(), v.end(), key,
                                   [&](Node a, int k) { return x->tin[a.u] < k; }) -
                       v.begin();
            };
            for (int e = 1; e < (int)cut.size(); e++) {
                int h = cut[e];
                auto l = rank(x->tin[h]), r = rank(x->tout[h]);
                if (l == r || (l == 0 && r == m))
                    continue;
                Pair a = pref[r] - pref[l], c = total - a;
                for (int i : active)
                    A[e][id[v[i].u]] += sign * (l <= i && i < r ? c : a).eval(radius[i]);
            }
        }
        for (int i = n; i > 1; i--)
            H[x->p[i]] += H[i];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    V w(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> w[i].x;
    for (auto &x : t)
        x.read();
    vector<Op> ops(q);
    for (auto &o : ops)
        cin >> o.type >> o.i >> o.x;
    for (int j = 0; j < 2; j++)
        idx[j].init(t[j], t[1 - j]);
    int B = max(4, int(3.1 * cbrt(n * log2(n + 1))));
    for (int l = 0; l < q; l += B) {
        int r = min(l + B, q);
        I keys[3];
        for (int k = l; k < r; k++)
            keys[ops[k].type].push_back(ops[k].i);
        for (auto &v : keys) {
            sort(v.begin(), v.end());
            v.erase(unique(v.begin(), v.end()), v.end());
        }
        I &dirty = keys[0];
        int m = dirty.size();
        V pot(m);
        I id(n + 1, -1);
        for (int i = 0; i < m; i++)
            id[dirty[i]] = i;
        Batch a[2];
        for (auto &x : t)
            x.reset();
        for (int j = 0; j < 2; j++) {
            a[j].init(t[j], keys[j + 1], dirty);
            a[j].build(idx[j], w, id, j ? nullptr : &pot);
        }
        auto &X = a[0], &Y = a[1];
        F E;
        for (int i = 2; i <= n; i++)
            E += X.base[i] * X.H[i];
        int h = X.cut.size(), k = Y.cut.size();
        Matrix atoms(h, V(k)), rect = atoms;
        for (int i = 1; i <= n; i++)
            atoms[X.owner[i]][Y.owner[i]] += w[i];
        for (int step = l; step < r; step++) {
            auto [type, u, value] = ops[step];
            if (!type) {
                F diff = F(value) - w[u];
                int i = id[u];
                E += diff * pot[i];
                for (int j = 0; j < m; j++)
                    pot[j] += diff * X.dist[i][j] * Y.dist[i][j];
                X.change(i, diff, Y.dist[i]);
                Y.change(i, diff, X.dist[i]);
                atoms[X.owner[u]][Y.owner[u]] += diff;
                w[u] = value;
            } else
                t[type - 1].assign(u, value);
            if (t[0].zeros.size() > 1 || t[1].zeros.size() > 1) {
                cout << 0 << '\n';
                continue;
            }
            X.refresh();
            Y.refresh();
            F both = X.alpha * Y.alpha;
            F ans = both * E;
            // Constant and linear terms in the cut corrections.
            for (int i = 1; i < h; i++)
                ans += Y.alpha * X.b[i] * X.H[X.cut[i]];
            for (int j = 1; j < k; j++)
                ans += X.alpha * Y.b[j] * Y.H[Y.cut[j]];
            // Two cut corrections, using ALL current weights.
            rect = atoms;

            for (int i = h - 1; i > 0; i--)
                for (int j = 0; j < k; j++)
                    rect[X.parent[i]][j] += rect[i][j];
            for (int j = k - 1; j > 0; j--)
                for (int i = 0; i < h; i++)
                    rect[i][Y.parent[j]] += rect[i][j];
            for (int i = 1; i < h; i++)
                if (X.b[i].x)
                    for (int j = 1; j < k; j++)
                        if (Y.b[j].x) {
                            F p = rect[i][j], s = rect[i][0] - p, r = rect[0][j] - p,
                              d = rect[0][0] - p - s - r;
                            ans += X.b[i] * Y.b[j] * (p * d + s * r);
                        }
            cout << (ans * t[0].prod * t[1].prod).x << '\n';
        }
    }
}
