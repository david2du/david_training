#include <bits/stdc++.h>

using namespace std;

const int N = 200000 + 10;
int a[N];

inline void solve()
{
    int n = 0, k = 0;

    cin >> n >> k;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
    }
    sort(a, a + n);
    int cnt = (a + n) - lower_bound(a, a + n, a[n - 1]);

    if (k < cnt)
    {
        cout << "NO" << endl;
        return;
    }
    else
    {
        cout << "YES" << endl;
        for (int i = n - k; i < n; ++i)
            cout << a[i] << " ";
        for (int i = n - k - 1; i >= 0; --i)
            cout << a[i] << " ";
        cout << endl;
    }
}

int main()
{
    int t = 0;

    cin >> t;
    for (int i = 0; i < t; ++i)
    {
        solve();
    }

    return 0;
}