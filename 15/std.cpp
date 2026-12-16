#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;

struct Q {
    int x, y, id, sign;
};
struct Event {
    int l, r, id, sign;
};
struct M {
    U c, s, t;
};
M tab[1 << 18];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1), masks;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 0; i < (1 << 18); i++)
        if (__builtin_popcount(i) == 2 || __builtin_popcount(i) == 3)
            masks.push_back(i);
    vector<Q> qs;
    for (int i = 0, l, r, u, v; i < q; i++) {
        cin >> l >> r >> u >> v;
        for (auto [x, y, z] :
             {array<int, 3>{r, v, 1}, {l - 1, v, -1}, {r, u - 1, -1}, {l - 1, u - 1, 1}}) {
            qs.push_back({min(x, y), max(x, y), i, z});
        }
    }
    int B = max(1, int(n / sqrt(4 * q)));
    sort(qs.begin(), qs.end(), [&](Q a, Q b) {
        int x = a.x / B, y = b.x / B;
        return x != y ? x < y : (x & 1 ? a.y > b.y : a.y < b.y);
    });
    vector<vector<Event>> ev(n + 1);
    int x = 0, y = 0;
    for (int i = 0; i < 4 * q; i++) {
        auto t = qs[i];
        if (x != t.x && y)
            ev[y].push_back({min(x, t.x) + 1, max(x, t.x), i, x < t.x ? 1 : -1});
        x = t.x;
        if (y != t.y && x)
            ev[x].push_back({min(y, t.y) + 1, max(y, t.y), i, y < t.y ? 1 : -1});
        y = t.y;
    }
    vector<U> d(4 * q), ans(q);
    for (U i = 1; i <= U(n); i++) {
        for (int z : masks) {
            auto &b = tab[a[i] ^ z];
            b.c++;
            b.s += i;
            b.t += i * i;
        }
        for (auto [l, r, id, sg] : ev[i]) {
            U cur = 0;
            for (U j = l; j <= U(r); j++) {
                auto b = tab[a[j]];
                cur += b.c * j * j - 2 * j * b.s + b.t;
            }
            d[id] += sg * cur;
        }
    }
    U cur = 0;
    for (int i = 0; i < 4 * q; i++) {
        cur += d[i];
        ans[qs[i].id] += qs[i].sign * cur;
    }
    for (U v : ans)
        cout << v << '\n';
}
