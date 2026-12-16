#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;

const int N = 100005;
int p[N], tin[N], at[N], dep[N], lg2v[2 * N], st[18][2 * N], idx;
U len[N], distv[N], w[N], pref[N];
vector<int> g[N];
int low(int x, int y) { return dep[x] < dep[y] ? x : y; }
int lca(int x, int y) {
    int l = tin[x], r = tin[y];
    if (l > r)
        swap(l, r);
    int j = lg2v[r - l + 1];
    return low(st[j][l], st[j][r - (1 << j) + 1]);
}
struct M {
    U c, s, t;
    M shift(U d) const { return {c, s + c * d, t + 2 * d * s + c * d * d}; }
    M operator+(M b) const { return {c + b.c, s + b.s, t + b.t}; }
    M operator-(M b) const { return {c - b.c, s - b.s, t - b.t}; }
    U cross(M b) const { return t * b.c + c * b.t + 2 * s * b.s; }
};
M sub[N], all[N];
struct Event {
    int l, r, id, sign;
};
struct Node {
    int x;
    M a, b;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    for (int i = 1; i <= n; i++)
        cin >> w[i];
    for (int i = 2; i <= n; i++) {
        cin >> p[i] >> len[i];
        g[p[i]].push_back(i);
        dep[i] = dep[p[i]] + 1;
        distv[i] = distv[p[i]] + len[i];
    }
    vector<int> stack{1};
    while (stack.size()) {
        int x = stack.back();
        stack.pop_back();
        if (x > 0) {
            tin[x] = idx;
            st[0][idx++] = x;
            for (int y : g[x])
                stack.push_back(-x), stack.push_back(y);
        } else
            st[0][idx++] = -x;
    }
    for (int i = 2; i <= idx; i++)
        lg2v[i] = lg2v[i / 2] + 1;
    for (int j = 1; (1 << j) <= idx; j++)
        for (int i = 0; i + (1 << j) <= idx; i++)
            st[j][i] = low(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
    int B = max(1, int(n / sqrt(q) * 0.45));
    vector<vector<int>> order(n / B + 1);
    vector<vector<Event>> ev(n / B + 1);
    for (int i = 1; i <= n; i++)
        order[(i - 1) / B].push_back(i);
    auto before = [](int i, int j) { return tin[i] < tin[j]; };
    for (auto &v : order)
        sort(v.begin(), v.end(), before);
    vector<U> ans(q);
    vector<int> va, vb;
    vector<Node> path;
    auto fringe = [&](int x, int y) {
        va.clear();
        vb.clear();
        path.clear();
        for (int i : order[x / B])
            if (i <= x)
                va.push_back(i);
        for (int i : order[y / B])
            if (i <= y)
                vb.push_back(i);
        U res = 0;
        auto attach = [&](Node &u, Node v) {
            U d = distv[v.x] - distv[u.x];
            M a = v.a.shift(d), b = v.b.shift(d);
            res += u.a.cross(b) + u.b.cross(a);
            u.a = u.a + a;
            u.b = u.b + b;
        };
        size_t i = 0, j = 0;
        while (i < va.size() || j < vb.size()) {
            int v = (j == vb.size() || (i < va.size() && before(va[i], vb[j]))) ? va[i] : vb[j];
            Node cur{v, {}, {}};
            if (i < va.size() && va[i] == v)
                cur.a.c = w[v], i++;
            if (j < vb.size() && vb[j] == v)
                cur.b.c = w[v], j++;
            if (path.size()) {
                int z = lca(v, path.back().x);
                while (path.size() > 1 && dep[path[path.size() - 2].x] >= dep[z]) {
                    Node t = path.back();
                    path.pop_back();
                    attach(path.back(), t);
                }
                if (path.back().x != z) {
                    Node t = path.back();
                    path.back() = {z, {}, {}};
                    attach(path.back(), t);
                }
            }
            path.push_back(cur);
        }
        while (path.size() > 1) {
            Node t = path.back();
            path.pop_back();
            attach(path.back(), t);
        }
        return res;
    };
    for (int i = 0, l, r, u, v; i < q; i++) {
        cin >> l >> r >> u >> v;
        auto corner = [&](int x, int y, int sign) {
            if (!x || !y)
                return;
            int a = x / B, b = y / B;
            if (a)
                ev[a].push_back({1, y, i, sign});
            if (b && x % B)
                ev[b].push_back({a * B + 1, x, i, sign});
            if (x % B && y % B)
                ans[i] += sign * fringe(x, y);
        };
        corner(r, v, 1);
        corner(l - 1, v, -1);
        corner(r, u - 1, -1);
        corner(l - 1, u - 1, 1);
    }
    for (int k = 1; k <= n / B; k++)
        if (ev[k].size()) {
            for (int i = 1; i <= n; i++)
                sub[i] = {i <= k * B ? w[i] : 0, 0, 0};
            for (int i = n; i >= 2; i--)
                sub[p[i]] = sub[p[i]] + sub[i].shift(len[i]);
            all[1] = sub[1];
            for (int i = 2; i <= n; i++)
                all[i] = sub[i] + (all[p[i]] - sub[i].shift(len[i])).shift(len[i]);
            for (int i = 1; i <= n; i++)
                pref[i] = pref[i - 1] + all[i].t * w[i];
            for (auto [l, r, id, sign] : ev[k])
                ans[id] += sign * (pref[r] - pref[l - 1]);
        }
    for (U x : ans)
        cout << x << '\n';
}
