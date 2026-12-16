#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;

struct M {
    U c = 0, s = 0, t = 0;
    void add(M b) {
        c += b.c;
        s += b.s;
        t += b.t;
    }
    void point(U i) { add({1, i, i * i}); }
};
struct Op {
    int o, l, r, x;
    M ans;
};
const int V = 100000;
int root[V + 2], fa[200005], val[200005];
M a[200005];
int get(int i) {
    while (i != fa[i])
        i = fa[i] = fa[fa[i]];
    return i;
}
void moveTo(int x, int y) {
    int i = root[x], j = root[y];
    if (!i)
        return;
    if (a[i].c < a[j].c)
        swap(i, j);
    if (j)
        fa[j] = i, a[i].add(a[j]);
    root[x] = 0;
    root[y] = i;
    val[i] = y;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    vector<int> b(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> b[i];
    vector<Op> ops(q);
    for (auto &e : ops)
        cin >> e.o >> e.l >> e.r >> e.x;
    int B = sqrt(n) * 0.85 + 1;
    for (int L = 1; L <= n; L += B) {
        int R = min(n, L + B - 1), tag = 0, mx = 0;
        auto build = [&]() {
            for (int i = L; i <= R; i++) {
                int x = b[i] + tag;
                mx = max(mx, b[i]);
                int &j = root[x];
                if (!j)
                    j = i, val[i] = x, a[i] = {};
                fa[i] = j;
                a[j].point(i);
            }
        };
        build();
        for (auto &e : ops) {
            int l = max(L, e.l), r = min(R, e.r), x = e.x;
            if (l > r)
                continue;
            if (e.o == 2) {
                if (l == L && r == R) {
                    if (x <= mx)
                        e.ans.add(a[root[x + tag]]);
                } else
                    for (int i = l; i <= r; i++)
                        if (val[get(i)] == x + tag)
                            e.ans.point(i);
            } else if (x && x < mx) {
                if (l != L || r != R) {
                    for (int i = L; i <= R; i++) {
                        int z = val[get(i)];
                        root[z] = 0;
                        b[i] = z - tag;
                    }
                    for (int i = l; i <= r; i++)
                        if (b[i] > x)
                            b[i] -= x;
                    build();
                } else if (mx > 2 * x) {
                    // Protect the low values before shifting the origin.
                    for (int i = x; i >= 0; i--)
                        moveTo(tag + i, tag + i + x);
                    tag += x;
                    mx -= x;
                } else {
                    for (int i = x + 1; i <= mx; i++)
                        moveTo(tag + i, tag + i - x);
                    mx = x;
                }
            }
        }
        for (int i = L; i <= R; i++)
            root[val[get(i)]] = 0;
    }
    for (auto &e : ops)
        if (e.o == 2)
            cout << e.ans.c * e.ans.t - e.ans.s * e.ans.s << '\n';
}
