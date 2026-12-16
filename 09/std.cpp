#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;

// l[k], r[k] sum endpoint weights for prefixes and suffixes with k failures.
struct Node {
    U l[3]{}, r[3]{}, ans = 0;
    int bad = 0;
};
Node join(const Node &a, const Node &b) {
    Node c;
    c.bad = min(3, a.bad + b.bad);
    c.ans = a.ans + b.ans;
    for (int i = 0; i < 3; i++) {
        c.ans += a.r[i] * b.l[2 - i];
        c.l[i] = a.l[i] + (i >= a.bad ? b.l[i - a.bad] : 0);
        c.r[i] = b.r[i] + (i >= b.bad ? a.r[i - b.bad] : 0);
    }
    return c;
}
struct Op {
    int o, l, r, x;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    vector<int> a(n + 2), tmp(n + 2), pre(n + 2), nxt(n + 2), id(n + 2), ord(n), work(n);
    vector<U> w(n + 2), s(n + 2), ans(q);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++) {
        cin >> w[i];
        s[i] = s[i - 1] + w[i];
    }
    vector<Op> op(q);
    for (auto &v : op) {
        cin >> v.o >> v.l;
        if (v.o == 2)
            cin >> v.r;
        else
            v.r = v.l;
        cin >> v.x;
    }
    int B = sqrt(n) + 1;
    for (int start = 0; start < q; start += B) {
        int end = min(q, start + B);
        vector<int> cut{1, n + 1}, qs, dirty;
        for (int i = start; i < end; i++) {
            auto v = op[i];
            cut.push_back(v.l);
            cut.push_back(v.r + 1);
            if (v.o == 1)
                dirty.push_back(v.l);
            else
                qs.push_back(i);
        }
        sort(cut.begin(), cut.end());
        cut.erase(unique(cut.begin(), cut.end()), cut.end());
        int K = cut.size() - 1;
        vector<Node> seg(K);
        vector<int> first(K), last(K), dyn(K);
        for (int j = 0; j < K; j++) {
            int L = cut[j], R = cut[j + 1] - 1;
            first[j] = L;
            last[j] = R;
            for (int i = L; i <= R; i++) {
                id[i] = j;
                pre[i] = i - 1;
                nxt[i] = i + 1;
                if (i > L)
                    seg[j].ans += w[i - 1] * w[i];
            }
        }
        for (int i : dirty)
            dyn[id[i]] = i;
        fill(work.begin(), work.end(), 0);
        for (int i = 1; i <= n; i++)
            work[a[i] - 1]++;
        partial_sum(work.begin(), work.end(), work.begin());
        for (int i = 1; i <= n; i++)
            ord[--work[a[i] - 1]] = i;
        sort(qs.begin(), qs.end(), [&](int i, int j) { return op[i].x < op[j].x; });
        int p = 0;
        for (int qi : qs) {
            auto v = op[qi];
            while (p < n && a[ord[p]] <= v.x) {
                int x = ord[p++], j = id[x], L = cut[j], R = cut[j + 1] - 1;
                int u = pre[x], y = nxt[x];
                // Only the pairs starting at prev(prev(x)), prev(x), x, next(x) can change.
                auto term = [&](int i) -> U {
                    if (i < L || i > R || nxt[i] > R)
                        return 0;
                    return (s[i] - s[pre[i]]) * (s[nxt[nxt[i]] - 1] - s[nxt[i] - 1]);
                };
                int z = u < L ? L - 1 : pre[u];
                auto &b = seg[j];
                b.ans -= term(z) + term(u) + term(y) + term(x);
                if (u >= L)
                    nxt[u] = y;
                else
                    first[j] = y;
                if (y <= R)
                    pre[y] = u;
                else
                    last[j] = u;
                b.ans += term(z) + term(u) + term(y);
            }
            for (int i : dirty)
                tmp[i] = a[i];
            for (int i = start; i < qi; i++)
                if (op[i].o == 1)
                    tmp[op[i].l] = op[i].x;
            Node res;
            for (int j = id[v.l]; j <= id[v.r]; j++) {
                Node b = seg[j];
                int L = cut[j], R = cut[j + 1] - 1;
                if (int x = dyn[j]) {
                    b.bad = tmp[x] > v.x;
                    b.l[b.bad] = b.r[b.bad] = w[x];
                } else {
                    int u = L, y = R, f = first[j], g = last[j];
                    for (int k = 0; k < 3; k++) {
                        b.l[k] = s[f - 1] - s[u - 1];
                        b.r[k] = s[y] - s[g];
                        b.bad = k;
                        if (f > R)
                            break;
                        u = f;
                        y = g;
                        f = nxt[f];
                        g = pre[g];
                        b.bad = k + 1;
                    }
                }
                res = join(res, b);
            }
            ans[qi] = res.ans;
        }
        for (int i = start; i < end; i++)
            if (op[i].o == 1)
                a[op[i].l] = op[i].x;
    }
    for (int i = 0; i < q; i++)
        if (op[i].o == 2)
            cout << ans[i] << '\n';
}
