#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const ll N = 500000 + 10;
const ll NEG_INF = -(1LL << 60);

// 一组元素的累计增量、历史最大前缀增量（包含空前缀）。
struct Tag
{
    ll add = 0, peak = 0;

    void append(Tag t)
    {
        peak = max(peak, add + t.peak);
        add += t.add;
    }
};

struct Node
{
    ll l;
    ll r;
    ll mx;
    ll smx;
    ll sum;
    ll num;
    ll B;
    Tag top, other; // 最大值组、其余元素组

    Node(ll L = 0, ll R = 0) : l(L), r(R), mx(0), smx(NEG_INF), sum(0), num(0), B(0) {}
    ll len()
    {
        return r - l + 1;
    }
    ll mid()
    {
        return l + (r - l) / 2;
    }
};

ll a[N];
// n <= 500000，树高至多 19 条边，按堆编号小于 2^20。
Node seg[1 << 20];

inline ll lc(ll x) { return 2 * x; }
inline ll rc(ll x) { return 2 * x + 1; }

void push_up(ll now)
{
    seg[now].sum = seg[lc(now)].sum + seg[rc(now)].sum;
    seg[now].mx = max(seg[lc(now)].mx, seg[rc(now)].mx);
    seg[now].B = max(seg[lc(now)].B, seg[rc(now)].B);
    if (seg[lc(now)].mx == seg[rc(now)].mx)
    {
        seg[now].smx = max(seg[lc(now)].smx, seg[rc(now)].smx);
        seg[now].num = seg[lc(now)].num + seg[rc(now)].num;
    }
    else
    {
        seg[now].smx = max(max(seg[lc(now)].smx, seg[rc(now)].smx), min(seg[lc(now)].mx, seg[rc(now)].mx));
        seg[now].num = (seg[lc(now)].mx > seg[rc(now)].mx) ? seg[lc(now)].num : seg[rc(now)].num;
    }
}

void build(ll l, ll r, ll now = 1)
{
    seg[now].l = l;
    seg[now].r = r;
    if (l == r)
    {
        seg[now].sum = a[l];
        seg[now].mx = a[l];
        seg[now].smx = NEG_INF;
        seg[now].num = 1;
        seg[now].B = a[l];
        return;
    }
    build(l, seg[now].mid(), lc(now));
    build(seg[now].mid() + 1, r, rc(now));
    push_up(now);
}

// 只有在两组的大小关系保持严格不变时，才可在整段打标记。
void apply_tag(ll now, Tag top, Tag other)
{
    Node &x = seg[now];
    // 这段操作中，区间最高值始终来自原来的最大值组。
    x.B = max(x.B, x.mx + top.peak);
    x.sum += x.num * top.add + (x.len() - x.num) * other.add;
    x.mx += top.add;
    if (x.smx != NEG_INF)
        x.smx += other.add;
    x.top.append(top);
    x.other.append(other);
}

void push_down(ll now)
{
    Node &x = seg[now];
    if (!x.top.add && !x.top.peak && !x.other.add && !x.other.peak)
        return;

    // 两个儿子还没收到这段操作。先用旧值确定谁含有父区间的最大值。
    ll left = lc(now), right = rc(now);
    ll old_mx = max(seg[left].mx, seg[right].mx);
    apply_tag(left, seg[left].mx == old_mx ? x.top : x.other, x.other);
    apply_tag(right, seg[right].mx == old_mx ? x.top : x.other, x.other);
    x.top = x.other = Tag{};
}

void add(ll l, ll r, ll k, ll now = 1)
{
    if (l <= seg[now].l && seg[now].r <= r)
    {
        Tag delta{k, max(0LL, k)};
        apply_tag(now, delta, delta);
        return;
    }
    push_down(now);
    if (l <= seg[now].mid())
        add(l, r, k, lc(now));
    if (seg[now].mid() < r)
        add(l, r, k, rc(now));
    push_up(now);
}

void change(ll l, ll r, ll t, ll now = 1)
{
    if (t >= seg[now].mx)
        return;
    if (l <= seg[now].l && seg[now].r <= r && t > seg[now].smx)
    {
        // smx < t < mx，只降低最大值组，历史峰值不变。
        apply_tag(now, Tag{t - seg[now].mx, 0}, Tag{});
        return;
    }
    push_down(now);
    if (l <= seg[now].mid())
        change(l, r, t, lc(now));
    if (seg[now].mid() < r)
        change(l, r, t, rc(now));
    push_up(now);
}

ll mx(ll l, ll r, ll now = 1)
{
    if (l <= seg[now].l && seg[now].r <= r)
    {
        return seg[now].mx;
    }
    push_down(now);
    ll ans = NEG_INF;
    if (l <= seg[now].mid())
        ans = max(ans, mx(l, r, lc(now)));
    if (seg[now].mid() < r)
        ans = max(ans, mx(l, r, rc(now)));
    return ans;
}

ll mxB(ll l, ll r, ll now = 1)
{
    if (l <= seg[now].l && seg[now].r <= r)
    {
        return seg[now].B;
    }
    push_down(now);
    ll ans = NEG_INF;
    if (l <= seg[now].mid())
        ans = max(ans, mxB(l, r, lc(now)));
    if (seg[now].mid() < r)
        ans = max(ans, mxB(l, r, rc(now)));
    return ans;
}

ll sum(ll l, ll r, ll now = 1)
{
    if (l <= seg[now].l && seg[now].r <= r)
        return seg[now].sum;
    push_down(now);
    ll ans = 0;
    if (l <= seg[now].mid())
        ans += sum(l, r, lc(now));
    if (seg[now].mid() < r)
        ans += sum(l, r, rc(now));
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll n = 0, m = 0;
    cin >> n >> m;
    for (ll i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, n);
    for (ll i = 0; i < m; ++i)
    {
        ll op = 0, l = 0, r = 0;
        cin >> op >> l >> r;
        if (op == 1)
        {
            ll k = 0;
            cin >> k;
            add(l, r, k);
        }
        else if (op == 2)
        {
            ll v = 0;
            cin >> v;
            change(l, r, v);
        }
        else if (op == 3)
        {
            cout << sum(l, r) << '\n';
        }
        else if (op == 4)
        {
            cout << mx(l, r) << '\n';
        }
        else
        {
            cout << mxB(l, r) << '\n';
        }
    }

    return 0;
}
