#include <bits/stdc++.h>

using namespace std;

const int N = 110;
bool on[N];

int main()
{
    int n = 0, m = 0;

    cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        int a = 0;
        cin >> a;
        on[a] = true;
    }

    for (int i = 0; i < m; ++i)
    {
        int x = 0, y = 0;
        cin >> x >> y;
        on[x] ^= 1;
        on[y] ^= 1;
    }

    for (int i = 0; i < 110; ++i)
    {
        if (on[i])
            cout << i << " ";
    }
    cout << endl;

    return 0;
}