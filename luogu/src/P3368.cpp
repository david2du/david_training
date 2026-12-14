#include <bits/stdc++.h>

using namespace std;

const int N = 500000 + 10;

int bit[N];

inline int lowbit(int x)
{
    return x & (-x);
}
int n;
void add(int x, int y)
{
    while (x <= n)
    {
        bit[x] += y;
        x += lowbit(x);
    }
}

int pre(int x)
{
    int ans = 0;
    while (x > 0)
    {
        ans += bit[x];
        x -= lowbit(x);
    }
    return ans;
}

int main()
{
    int m = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int a = 0;
        cin >> a;
        add(i, a);
    }
    for (int i = 0; i < m; ++i)
    {
        int op = 0, x = 0, y = 0;
        cin >> op >> x >> y;
        if (op == 1)
        {
            add(x, y);
        }
        else
        {
            cout << pre(y) - pre(x - 1) << endl;
        }
    }

    return 0;
}