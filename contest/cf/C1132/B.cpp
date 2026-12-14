#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

ll EXP[25];
ll arr[110];
ll cnt[25];

int main()
{
    ll t = 0;

    for (ll i = 0; i < 25; ++i)
        EXP[i] = (1LL << i);

    cin >> t;
    for (ll i = 0; i < t; ++i)
    {

        ll n = 0;
        cin >> n;
        fill(cnt, cnt + 25, 0);
        for (ll j = 0; j < n; ++j)
        {
            cin >> arr[j];
            cnt[arr[j]]++;
        }
        ll a = 0, b = 0;
        for (ll j = 24; j >= 0; --j)
        {
            // a += EXP[j] * (cnt[j] / 2);
            // b += EXP[j] * (cnt[j] / 2);
            for (ll k = 0; k < cnt[j]; ++k)
            {
                if (a <= b)
                    a += EXP[j];
                else
                    b += EXP[j];
                // cout << a << " " << b << "f" << j << endl;
            }
        }
        cout << a * b << endl;
    }

    return 0;
}