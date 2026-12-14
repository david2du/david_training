#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const ll N = 500000 + 10;
const ll INF = (1LL << 60);

struct Node
{
    ll l;
    ll r;
    ll mx;
    ll smx;
    ll sum;
    ll num;
    ll B;
    ll lazy;

    Node(ll L = 0, ll R = 0) : l(L), r(R), mx(0), smx(-1), sum(0), num(0), B(0), lazy(0) {}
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
Node seg[4 * N];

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
        seg[now].smx = -INF; // 保证能计入
        seg[now].num = 1;
        seg[now].B = a[l];
        return;
    }
    build(l, seg[now].mid(), lc(now));
    build(seg[now].mid() + 1, r, rc(now));
    push_up(now);
}

void addtag(ll now, ll t) // 把tag传到节点
{
    if (t > seg[now].mx)
        return;
    seg[now].sum -= seg[now].num * (seg[now].mx - t);
    seg[now].mx = t;
    seg[now].B = max(seg[now].B, seg[now].mx);
}

void push_down(ll now)
{
    seg[lc(now)].lazy += seg[now].lazy;
    seg[lc(now)].sum += seg[lc(now)].len() * seg[now].lazy;
    seg[lc(now)].smx += seg[now].lazy;
    seg[lc(now)].mx += seg[now].lazy; // 要加，但是是为了防止从addtag的第一个判断跳掉
    seg[lc(now)].B = max(seg[lc(now)].B, seg[lc(now)].mx);

    seg[rc(now)].lazy += seg[now].lazy;
    seg[rc(now)].sum += seg[rc(now)].len() * seg[now].lazy;
    seg[rc(now)].smx += seg[now].lazy;
    seg[rc(now)].mx += seg[now].lazy; // 要加，但是是为了防止从addtag的第一个判断跳掉
    seg[rc(now)].B = max(seg[rc(now)].B, seg[rc(now)].mx);

    addtag(lc(now), seg[now].mx);
    addtag(rc(now), seg[now].mx);

    seg[now].lazy = 0;
}

void add(ll l, ll r, ll k, ll now = 1)
{
    if (l <= seg[now].l && seg[now].r <= r)
    {
        seg[now].sum += seg[now].len() * k;
        seg[now].lazy += k;
        seg[now].mx += k;
        if (seg[now].smx != -INF)
            seg[now].smx += k;
        seg[now].B = max(seg[now].B, seg[now].mx);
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
    if (l <= seg[now].l && seg[now].r <= r && t > seg[now].smx) // 比次大大，只有最大值受影响
    {
        addtag(now, t);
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
    ll ans = 0;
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
    ll ans = 0;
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
            cout << sum(l, r) << endl;
        }
        else if (op == 4)
        {
            cout << mx(l, r) << endl;
        }
        else
        {
            cout << mxB(l, r) << endl;
        }
    }

    return 0;
}
