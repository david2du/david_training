#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const ll N = 100000 + 10;

ll a[N];

struct Node
{
    ll l;
    ll r;
    ll sum;
    ll cnt; // excited state count

    Node(ll L = 0, ll R = 0, ll S = 0, ll C = 0) : l(L), r(R), sum(S), cnt(C) {}
    ll len() { return r - l + 1; }
    ll mid() { return l + (r - l) / 2; }
};
Node seg[4 * N];

inline ll lc(ll x) { return 2 * x; };
inline ll rc(ll x) { return 2 * x + 1; };

inline void push_up(ll now)
{
    seg[now].sum = seg[lc(now)].sum + seg[rc(now)].sum;
    seg[now].cnt = seg[lc(now)].cnt + seg[rc(now)].cnt;
}

void build(ll l, ll r, ll now = 1)
{
    if (l > r)
        return;
    seg[now] = Node(l, r);
    if (l == r)
    {
        seg[now].sum = a[l];
        seg[now].cnt = (a[l] != 1);
        return;
    }
    ll mid = l + (r - l) / 2;
    build(l, mid, lc(now));
    build(mid + 1, r, rc(now));
    push_up(now);
}

void sqroot(ll l, ll r, ll now = 1)
{
    if (seg[now].cnt == 0)
        return;
    if (l <= seg[now].l && seg[now].r <= r && seg[now].len() == 1)
    {
        // seg[now].sum = (ll)floor(sqrt((double)(seg[now].sum)));
        ll s = (ll)sqrt((double)seg[now].sum);
        while ((__int128)s * s > seg[now].sum)
            --s;
        while ((__int128)(s + 1) * (s + 1) <= seg[now].sum)
            ++s;
        seg[now].sum = s;
        seg[now].cnt = (seg[now].sum != 1);
        return;
    }
    ll mid = seg[now].mid();
    if (l <= mid)
        sqroot(l, r, lc(now));
    if (r > mid)
        sqroot(l, r, rc(now));
    push_up(now);
}

ll sum(ll l, ll r, ll now = 1)
{
    if (l <= seg[now].l && seg[now].r <= r)
    {
        return seg[now].sum;
    }
    ll mid = seg[now].mid();
    ll ans = 0;
    if (l <= mid)
        ans += sum(l, r, lc(now));
    if (r > mid)
        ans += sum(l, r, rc(now));
    return ans;
}

void solve(ll n)
{
    for (ll i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, n);
    ll m = 0;
    cin >> m;
    for (ll i = 0; i < m; ++i)
    {
        ll t = 0, x = 0, y = 0;
        cin >> t >> x >> y;
        if (x > y)
            swap(x, y);
        if (t == 0)
            sqroot(x, y);
        else
            cout << sum(x, y) << endl;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    ll cnt = 0;
    ll n;
    while (cin >> n)
    {
        cout << "Case #" << ++cnt << ":" << endl;
        solve(n);
        cout << endl;
    }

    return 0;
}