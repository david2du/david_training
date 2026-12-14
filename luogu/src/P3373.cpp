#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const ll N = 100000 + 10;
// const ll N = 100 + 10;
ll m;

struct Node
{
    ll l;
    ll r;
    ll lazyadd;
    ll lazymult;
    ll sum;
    Node()
    {
        l = 0;
        r = 0;
        lazyadd = 0;
        lazymult = 1;
        sum = 0;
    }
};

Node seg[4 * N];
ll a[N];

void pushlazy(ll id)
{
    seg[id * 2].lazyadd = (seg[id * 2].lazyadd * seg[id].lazymult + seg[id].lazyadd) % m;
    seg[id * 2 + 1].lazyadd = (seg[id * 2 + 1].lazyadd * seg[id].lazymult + seg[id].lazyadd) % m;

    seg[id * 2].lazymult *= seg[id].lazymult;
    seg[id * 2].lazymult %= m;
    seg[id * 2 + 1].lazymult *= seg[id].lazymult;
    seg[id * 2 + 1].lazymult %= m;

    seg[id * 2].sum = (seg[id * 2].sum * seg[id].lazymult + (seg[id * 2].r - seg[id * 2].l + 1) * seg[id].lazyadd) % m;
    seg[id * 2 + 1].sum = (seg[id * 2 + 1].sum * seg[id].lazymult + (seg[id * 2 + 1].r - seg[id * 2 + 1].l + 1) * seg[id].lazyadd) % m;

    seg[id].lazyadd = 0;
    seg[id].lazymult = 1;
}

inline void update(ll id)
{
    seg[id].sum = (seg[id * 2].sum + seg[id * 2 + 1].sum) % m;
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
        seg[id].sum += (k * (seg[id].r - seg[id].l + 1)) % m;
        seg[id].lazyadd += k;
        return;
    }
    pushlazy(id);
    add(l, r, k, id * 2);
    add(l, r, k, id * 2 + 1);
    update(id);
}

void mult(ll l, ll r, ll k, ll id = 1)
{
    if (r < seg[id].l || l > seg[id].r)
        return;
    if (l <= seg[id].l && r >= seg[id].r)
    {
        seg[id].sum *= k;
        seg[id].sum %= m;
        seg[id].lazyadd *= k;
        seg[id].lazyadd %= m;
        seg[id].lazymult *= k;
        seg[id].lazymult %= m;
        return;
    }
    pushlazy(id);
    add(l, r, k, id * 2);
    add(l, r, k, id * 2 + 1);
    update(id);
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
    return (sum(l, r, id * 2) + sum(l, r, id * 2 + 1)) % m;
}

int main()
{
    ll n = 0, q = 0;

    cin >> n >> q >> m;
    for (ll i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, n);
    for (ll i = 0; i < q; ++i)
    {
        ll c = 0, x = 0, y = 0;
        cin >> c >> x >> y;
        if (c == 1)
        {
            ll k = 0;
            cin >> k;
            mult(x, y, k);
        }
        else if (c == 2)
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