#include <bits/stdc++.h>

using namespace std;

inline bool check(int x, int k)
{
    int n = x / 3, m = x % 3;
    k -= (m != 0);
    int dbl = k - n, sgl = 2 * n - k;
    if (dbl < 0 || sgl < 0 || sgl > dbl + 1)
        return false;
    return true;
}

int main()
{
    int t = 0;

    cin >> t;
    for (int tc = 0; tc < t; ++tc)
    {
        int x = 0, k = 0;
        cin >> x >> k;
        if (check(x, k))
            cout << "yEs" << endl;
        else
            cout << "nO" << endl;
    }

    return 0;
}