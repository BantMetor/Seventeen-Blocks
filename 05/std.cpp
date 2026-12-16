#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using U = uint32_t;

struct P {
    ll k, b;
    ll at(ll x) const { return k * x + b; }
    P operator+(P p) const { return {k + p.k, b + p.b}; }
};
using H = vector<P>;
bool earlier(P a, P b, P c, P d) {
    return (__int128)(a.b - b.b) * (d.k - c.k) < (__int128)(c.b - d.b) * (b.k - a.k);
}
void push(H &h, P p) {
    if (h.size() && h.back().k == p.k) {
        if (h.back().b >= p.b)
            return;
        h.pop_back();
    }
    while (h.size() > 1 && !earlier(h[h.size() - 2], h.back(), h.back(), p))
        h.pop_back();
    h.push_back(p);
}
H unite(const H &a, const H &b) {
    H t, h;
    t.reserve(a.size() + b.size());
    h.reserve(a.size() + b.size());
    merge(a.begin(), a.end(), b.begin(), b.end(), back_inserter(t),
          [](P x, P y) { return x.k < y.k; });
    for (P p : t)
        push(h, p);
    return h;
}
H sumHull(const H &a, const H &b) {
    H h;
    h.reserve(a.size() + b.size());
    size_t i = 0, j = 0;
    while (true) {
        push(h, a[i] + b[j]);
        if (i + 1 == a.size() && j + 1 == b.size())
            break;
        if (j + 1 == b.size() || (i + 1 < a.size() && earlier(a[i], a[i + 1], b[j], b[j + 1])))
            i++;
        else
            j++;
    }
    return h;
}
ll ask(const H &h, ll x) {
    int l = 0, r = h.size() - 1;
    while (l < r) {
        int mid = (l + r) / 2;
        if (h[mid].at(x) < h[mid + 1].at(x))
            l = mid + 1;
        else
            r = mid;
    }
    return h[l].at(x);
}
struct Node {
    H neg, pos, best;
};
ll a[100005];
Node build(int l, int r) {
    if (r - l < 20) {
        Node t;
        int size = r - l + 1;
        t.neg.reserve(size);
        t.pos.reserve(size);
        t.best.reserve(size);
        for (int i = r; i >= l; i--)
            push(t.neg, {-i, -a[i]});
        for (int i = l; i <= r; i++)
            push(t.pos, {i, a[i]});
        // For each slope, keep only the greatest intercept.
        for (int d = 0; d < size; d++) {
            ll best = LLONG_MIN;
            for (int i = l; i + d <= r; i++)
                best = max(best, a[i + d] - a[i]);
            push(t.best, {d, best});
        }
        return t;
    }
    int mid = (l + r) / 2;
    Node u = build(l, mid), v = build(mid + 1, r);
    return {unite(u.neg, v.neg), unite(u.pos, v.pos),
            unite(unite(u.best, v.best), sumHull(u.neg, v.pos))};
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;

    int B = max(24, int(sqrt(n) * 0.32));
    vector<Node> t;
    vector<ll> tag(n / B + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i += B)
        t.push_back(build(i, min(n, i + B - 1)));
    while (q--) {
        int o, l, r;
        ll x = 0;
        cin >> o >> l >> r;
        if (o == 1)
            cin >> x;
        ll mn = 1LL << 60, res = 0;
        for (int k = (l - 1) / B; k <= (r - 1) / B; k++) {
            int L = k * B + 1, R = min(n, L + B - 1);
            if (l <= L && R <= r) {
                if (o == 1)
                    tag[k] += x;
                else {
                    res = max({res, ask(t[k].best, tag[k]), ask(t[k].pos, tag[k]) - mn});
                    mn = min(mn, -ask(t[k].neg, tag[k]));
                }
            } else {
                for (int i = max(l, L); i <= min(r, R); i++)
                    if (o == 1)
                        a[i] += x * i;
                    else {
                        ll v = a[i] + tag[k] * i;
                        mn = min(mn, v);
                        res = max(res, v - mn);
                    }
                if (o == 1)
                    t[k] = build(L, R);
            }
        }
        if (o == 2)
            cout << res << '\n';
    }
}
