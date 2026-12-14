#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
const ll N = 6 + 10;

ll l[N], p[N];
ll f[N][N];

const ll INF = 1e15;

int main()
{
    int n = 0;

    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> l[i] >> p[i];
    }
    
    for (int i = 0 ;i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            f[i][j] = INF;
        }
    }
    f[0][1] = 0;
    for (int i = 1 ;i <= n; ++i)
    {
        for (int j = 1; j <= i + 1 && j <= l[i]; ++j)
        {
            f[i][j] = f[i - 1][j];
        }
        for (int j = l[i] + 1; j <= i + 1; ++j)
        {
            f[i][j] = min(f[i - 1][j], f[i - 1][j - 1] + p[i]);
        }
    }
    if (l[n] > n)
        cout << -1 << endl;
    else if (f[n - 1][l[n]] == INF)
        cout << -1 << endl;
    else
        cout << f[n - 1][l[n]] + p[n] << endl;

    return 0;
}