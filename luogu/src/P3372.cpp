#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const ll N = 100000 + 10;
// const ll N = 100 + 10;

struct Node
{
    ll l;
    ll r;
    ll lazy;
    ll sum;
};

Node seg[4 * N];
ll a[N];

void pushlazy(ll id)
{
    seg[id * 2].lazy += seg[id].lazy;
    seg[id * 2 + 1].lazy += seg[id].lazy;

    seg[id * 2].sum += (seg[id * 2].r - seg[id * 2].l + 1) * seg[id].lazy;
    seg[id * 2 + 1].sum += (seg[id * 2 + 1].r - seg[id * 2 + 1].l + 1) * seg[id].lazy;

    seg[id].lazy = 0;
}

void build(ll l, ll r, ll id = 1)
{
    if (l > r)
        return;
    seg[id].l = l;
    seg[id].r = r;
    if (l == r)
    {
        seg[id].sum = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(l, mid, id * 2);
    build(mid + 1, r, id * 2 + 1);
    seg[id].sum = seg[id * 2].sum + seg[id * 2 + 1].sum;
}

void add(ll l, ll r, ll k, ll id = 1)
{
    if (r < seg[id].l || l > seg[id].r)
        return;
    if (l <= seg[id].l && r >= seg[id].r)
    {
        seg[id].sum += (k * (seg[id].r - seg[id].l + 1));
        seg[id].lazy += k;
        return;
    }
    pushlazy(id);
    add(l, r, k, id * 2);
    add(l, r, k, id * 2 + 1);
    seg[id].sum = seg[id * 2].sum + seg[id * 2 + 1].sum;
}

void add2(ll l, ll r, ll k, ll id = 1)
{
    if (r < seg[id].l || l > seg[id].r)
        return;
    if (l <= seg[id].l && r >= seg[id].r)
    {
        seg[id].sum += (k * (seg[id].r - seg[id].l + 1));
        seg[id].lazy += k;
        return;
    }
    add(l, r, k, id * 2);
    add(l, r, k, id * 2 + 1);
    seg[id].sum = seg[id * 2].sum + seg[id * 2 + 1].sum + seg[id].lazy * (seg[id].r - seg[id].l + 1);
}

ll sum(ll l, ll r, ll id = 1)
{
    if (r < seg[id].l || l > seg[id].r)
        return 0;
    if (l <= seg[id].l && r >= seg[id].r)
    {
        return seg[id].sum;
    }
    pushlazy(id);
    return sum(l, r, id * 2) + sum(l, r, id * 2 + 1);
}

int main()
{
    ll n = 0, m = 0;

    cin >> n >> m;
    for (ll i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, n);
    for (ll i = 0; i < m; ++i)
    {
        ll c = 0, x = 0, y = 0;
        cin >> c >> x >> y;
        if (c == 1)
        {
            ll k = 0;
            cin >> k;
            add(x, y, k);
        }
        else
        {
            cout << sum(x, y) << endl;
        }
    }

    return 0;
}