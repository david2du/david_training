#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll M = 200000 + 10;
const ll L = 20;
ll st[L][M];

ll pw[L];

ll w, s;
void insert(ll x)
{
    st[0][s++] = x;
    ll lg = *lower_bound(pw, pw + 20, s);
    if (lg == s)
        w++;
    for (ll i = 1; i < w; ++i)
    {
        st[i][s - pw[i]] = max(st[i - 1][s - pw[i - 1]], st[i - 1][s - pw[i]]);
    }
}

ll query(ll l)
{
    if (l == 1)
        return st[0][s - 1];
    ll id = lower_bound(pw, pw + 20, l) - 1 - pw;
    return max(st[id][s - pw[id]], st[id][s - l]);
}

int main()
{
    pw[0] = 1;
    for (ll i = 1; i < 20; ++i)
        pw[i] = (1 << i);

    ll m = 0, d = 0;

    cin >> m >> d;
    ll t = 0;
    for (ll i = 0; i < m; ++i)
    {
        char c;
        cin >> c;
        if (c == 'A')
        {
            ll n = 0;
            cin >> n;
            insert((n + t) % d);
        }
        else
        {
            ll l = 0;
            cin >> l;
            cout << (t = query(l)) << endl;
            ;
        }
    }

    return 0;
}