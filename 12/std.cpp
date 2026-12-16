#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    int e;
    cin >> e;
    vector<vector<int>> rows(n + 1), dense;
    vector<int> name(n + 1), heavy(n + 1, -1), tmp(n + 1);
    iota(name.begin(), name.end(), 0);
    for (int i = 0, x, y; i < e; i++) {
        cin >> x >> y;
        rows[x].push_back(y);
    }
    int B = sqrt(e) + 1, H = e / B + 1;
    vector<vector<ll>> dot(H, vector<ll>(H));
    vector<int> freeIds;
    auto insert = [&](int h, int v) {
        for (int j = 0; j < (int)dense.size(); j++)
            if (h != j) {
                dot[h][j] += dense[j][v];
                dot[j][h] = dot[h][j];
            }
        dot[h][h] += 2 * dense[h][v] + 1;
        dense[h][v]++;
    };
    auto promote = [&](int x) {
        if (heavy[x] >= 0 || int(rows[x].size()) < B)
            return;
        int h;
        if (freeIds.empty()) {
            h = dense.size();
            dense.emplace_back(n + 1);
        } else {
            h = freeIds.back();
            freeIds.pop_back();
        }
        heavy[x] = h;
        for (int v : rows[x])
            insert(h, v);
    };
    for (int i = 1; i <= n; i++)
        promote(i);
    while (q--) {
        int o, a, b;
        cin >> o >> a >> b;
        int x = name[a], y = name[b];
        if (o == 1) {
            if (x == y)
                continue;
            if (rows[x].size() > rows[y].size()) {
                swap(name[a], name[b]);
                swap(x, y);
            }
            if (int h = heavy[x]; h >= 0) {
                for (int v : rows[x])
                    dense[h][v] = 0;
                for (int j = 0; j < H; j++)
                    dot[h][j] = dot[j][h] = 0;
                freeIds.push_back(h);
                heavy[x] = -1;
            }
            for (int v : rows[x]) {
                if (heavy[y] >= 0)
                    insert(heavy[y], v);
                rows[y].push_back(v);
            }
            vector<int>().swap(rows[x]);
            promote(y);
        } else {
            if (heavy[x] >= 0)
                swap(x, y);
            ll ans = 0;
            if (heavy[x] >= 0)
                ans = dot[heavy[x]][heavy[y]];
            else if (heavy[y] >= 0) {
                for (int v : rows[x])
                    ans += dense[heavy[y]][v];
            } else {
                for (int v : rows[x])
                    tmp[v]++;
                for (int v : rows[y])
                    ans += tmp[v];
                for (int v : rows[x])
                    tmp[v] = 0;
            }
            cout << ans << '\n';
        }
    }
}
