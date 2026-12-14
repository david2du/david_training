#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

const int N = 1000000 + 10;

struct Node
{
    ll sum;
    int mx;
    int smx;
    int num;
};

int a[N];
Node seg[N << 2];

inline int lc(int x) { return x << 1; }
inline int rc(int x) { return x << 1 | 1; }

void push_up(int now)
{
    seg[now].sum = seg[lc(now)].sum + seg[rc(now)].sum;
    seg[now].mx = max(seg[lc(now)].mx, seg[rc(now)].mx);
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

void build(int l, int r, int now)
{
    if (l == r)
    {
        seg[now].sum = a[l];
        seg[now].mx = a[l];
        seg[now].smx = -1;
        seg[now].num = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, lc(now));
    build(mid + 1, r, rc(now));
    push_up(now);
}

void addtag(int now, int t)
{
    if (t >= seg[now].mx)
        return;
    seg[now].sum -= 1LL * seg[now].num * (seg[now].mx - t);
    seg[now].mx = t;
}

void push_down(int now)
{
    addtag(lc(now), seg[now].mx);
    addtag(rc(now), seg[now].mx);
}

void change(int ql, int qr, int t, int l, int r, int now)
{
    if (t >= seg[now].mx)
        return;
    if (ql <= l && r <= qr && t > seg[now].smx) // 比次大大，只有最大值受影响
    {
        addtag(now, t);
        return;
    }
    int mid = (l + r) >> 1;
    push_down(now);
    if (ql <= mid)
        change(ql, qr, t, l, mid, lc(now));
    if (qr > mid)
        change(ql, qr, t, mid + 1, r, rc(now));
    push_up(now);
}

int query_mx(int ql, int qr, int l, int r, int now)
{
    if (ql <= l && r <= qr)
        return seg[now].mx;
    int mid = (l + r) >> 1;
    push_down(now);
    int ans = 0;
    if (ql <= mid)
        ans = max(ans, query_mx(ql, qr, l, mid, lc(now)));
    if (qr > mid)
        ans = max(ans, query_mx(ql, qr, mid + 1, r, rc(now)));
    return ans;
}

ll query_sum(int ql, int qr, int l, int r, int now)
{
    if (ql <= l && r <= qr)
        return seg[now].sum;
    int mid = (l + r) >> 1;
    push_down(now);
    ll ans = 0;
    if (ql <= mid)
        ans += query_sum(ql, qr, l, mid, lc(now));
    if (qr > mid)
        ans += query_sum(ql, qr, mid + 1, r, rc(now));
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--)
    {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; ++i)
            cin >> a[i];
        build(1, n, 1);
        while (m--)
        {
            int op, l, r;
            cin >> op >> l >> r;
            if (op == 0)
            {
                int t;
                cin >> t;
                change(l, r, t, 1, n, 1);
            }
            else if (op == 1)
                cout << query_mx(l, r, 1, n, 1) << '\n';
            else
                cout << query_sum(l, r, 1, n, 1) << '\n';
        }
    }
    return 0;
}
