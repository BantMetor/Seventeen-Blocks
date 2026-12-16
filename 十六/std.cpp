#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;

struct Edge {
    int u, v, b;
};
struct Q {
    int l, r, id;
};
struct Change {
    int x, y, k;
};
struct DSU {
    int D, cost = 0, bad = 0;
    vector<int> p, sz, xr, c, f, block;
    vector<Change> hist;
    DSU(int n)
        : D(sqrt(n) + 1), p(n + 1), sz(n + 1, 1), xr(n + 1), c(n + 1), f(n + 1), block(D + 1) {
        iota(p.begin(), p.end(), 0);
        f[1] = n;
        block[1 / D] = n;
    }
    pair<int, int> find(int x) {
        int b = 0;
        while (x != p[x])
            b ^= xr[x], x = p[x];
        return {x, b};
    }
    void account(int x, int v) {
        cost += v * min(c[x], sz[x] - c[x]);
        if (sz[x] & 1) {
            int d = abs(sz[x] - 2 * c[x]);
            f[d] += v;
            block[d / D] += v;
        }
    }
    void add(Edge e) {
        auto [x, a] = find(e.u);
        auto [y, b] = find(e.v);
        int k = a ^ b ^ e.b;
        if (x == y) {
            bad += k;
            hist.push_back({0, 0, k});
            return;
        }
        if (sz[x] < sz[y])
            swap(x, y);
        account(x, -1);
        account(y, -1);
        p[y] = x;
        xr[y] = k;
        sz[x] += sz[y];
        c[x] += k ? sz[y] - c[y] : c[y];
        hist.push_back({x, y, k});
        account(x, 1);
    }
    void undo(int mark) {
        while (int(hist.size()) > mark) {
            auto [x, y, k] = hist.back();
            hist.pop_back();
            if (!x) {
                bad -= k;
                continue;
            }
            account(x, -1);
            p[y] = y;
            xr[y] = 0;
            sz[x] -= sz[y];
            c[x] -= k ? sz[y] - c[y] : c[y];
            account(x, 1);
            account(y, 1);
        }
    }
    int answer() {
        if (bad)
            return -1;
        if (cost & 1)
            return cost;
        for (int i = 0; i < int(block.size()); i++)
            if (block[i]) {
                int j = i * D;
                while (!f[j])
                    j++;
                return cost + j;
            }
        return -1;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    int e;
    cin >> e;
    vector<Edge> a(e);
    for (auto &v : a)
        cin >> v.u >> v.v >> v.b;
    int B = max(1, int(e / sqrt(q)));
    vector<vector<Q>> g(e / B + 1);
    vector<int> ans(q);
    for (int i = 0, l, r; i < q; i++) {
        cin >> l >> r;
        g[(l - 1) / B].push_back({l - 1, r - 1, i});
    }
    DSU t(n);
    for (int j = 0; j < int(g.size()); j++) {
        int end = (j + 1) * B, r = end - 1;
        sort(g[j].begin(), g[j].end(), [](Q a, Q b) { return a.r < b.r; });
        for (auto [L, R, id] : g[j]) {
            while (r < R)
                t.add(a[++r]);
            int mark = t.hist.size();
            for (int i = L; i <= min(end - 1, R); i++)
                t.add(a[i]);
            ans[id] = t.answer();
            t.undo(mark);
        }
        t.undo(0);
    }
    for (int x : ans)
        cout << x << '\n';
}
