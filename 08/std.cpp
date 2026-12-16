#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;

const int N = 100005;
int up[18][N], dep[N], tin[N], tout[N], col[N], vis[N];
vector<int> g[N], e;
int lca(int x, int y) {
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 17; i >= 0; i--)
        if ((dep[x] - dep[y]) >> i & 1)
            x = up[i][x];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; i--)
        if (up[i][x] != up[i][y])
            x = up[i][x], y = up[i][y];
    return up[0][x];
}
struct Q {
    int l, r, z, id;
    ll k;
};
ll cnt[N], s[N], t[N], w[N], bucket[N];
int D;
void flip(int x) {
    int c = col[x], v = vis[x] ? -1 : 1;
    vis[x] ^= 1;
    ll d = dep[x];
    if (v < 0)
        cnt[c]--, s[c] -= d, t[c] -= d * d;
    ll delta = v * (cnt[c] * (1 + d * d) - 2 * d * s[c] + t[c]);
    if (v > 0)
        cnt[c]++, s[c] += d, t[c] += d * d;
    w[c] += delta;
    bucket[c / D] += delta;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    for (int i = 1; i <= n; i++)
        cin >> col[i];
    for (int i = 2, p; i <= n; i++) {
        cin >> p;
        g[p].push_back(i);
        dep[i] = dep[p] + 1;
        up[0][i] = p;
        for (int j = 1; j < 18; j++)
            up[j][i] = up[j - 1][up[j - 1][i]];
    }
    vector<int> st{1};
    while (st.size()) {
        int x = st.back();
        st.pop_back();
        if (x > 0) {
            tin[x] = e.size();
            e.push_back(x);
            st.push_back(-x);
            for (int y : g[x])
                st.push_back(y);
        } else
            tout[-x] = e.size(), e.push_back(-x);
    }
    vector<Q> a(q);
    vector<int> ans(q);
    for (int i = 0; i < q; i++) {
        int x, y;
        ll k;
        cin >> x >> y >> k;
        if (tin[x] > tin[y])
            swap(x, y);
        int z = lca(x, y);
        a[i] = {z == x ? tin[x] : tout[x], tin[y], z == x ? 0 : z, i, k};
    }
    int B = max(1, int(2 * n / sqrt(q)));
    D = sqrt(n) + 1;
    sort(a.begin(), a.end(), [&](Q x, Q y) {
        int i = x.l / B, j = y.l / B;
        return i != j ? i < j : (i & 1 ? x.r > y.r : x.r < y.r);
    });
    int l = 0, r = -1;
    for (auto [L, R, z, id, k] : a) {
        while (l > L)
            flip(e[--l]);
        while (r < R)
            flip(e[++r]);
        while (l < L)
            flip(e[l++]);
        while (r > R)
            flip(e[r--]);
        if (z)
            flip(z);
        int j = 0;
        while (j <= n / D && bucket[j] < k)
            k -= bucket[j++];
        for (int c = j * D; c <= n; c++) {
            if (w[c] >= k) {
                ans[id] = c;
                break;
            }
            k -= w[c];
        }
        if (z)
            flip(z);
    }
    for (int x : ans)
        cout << x << '\n';
}
