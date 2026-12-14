#include <bits/stdc++.h>

using namespace std;
// const int N = 1000000000;
// bitset<N + 100> np;
// vector<int> pme;

// inline void init()
// {
//     int mx = 0;
//     for (int i = 2; i < (N + 100); ++i)
//     {
//         if (!np[i])
//         {
//             if (i > 2)
//             {
//                 mx = max(mx, i - pme.back());

//                 if (pme.size() % 100000 == 0)
//                     cout << mx << endl;
//             }
//             pme.push_back(i);
//         }
//         for (auto p : pme)
//         {
//             if (p * i >= (N + 100))
//                 break;
//             np[i * p] = true;
//             if (i % p == 0)
//                 break;
//         }
//     }
// }

const int LMT = 300;

inline bool isp(int x)
{
    for (int i = 2; i * i < x; ++i)
        if (x % i == 0)
            return false;
    return true;
}

int gcd(int a, int b)
{
    if (a % b == 0)
        return b;
    return gcd(b, a % b);
}

inline void solve()
{
    int a = 0, b = 0;

    cin >> a >> b;
    int lft = b - a;
    if (!lft)
    {
        cout << 0 << endl;
        return;
    }
    vector<int> v;
    while (lft)
    {
        for (int i = lft; i > 0; --i)
            if (gcd(a, i) == 1)
            {
                v.push_back(i);
                lft -= i;
                a += i;
                break;
            }
    }
    cout << v.size() << endl;
    for (auto x : v)
        cout << x << " ";
    cout << endl;
}

int main()
{
    int t = 0;

    // init();
    cin >> t;
    for (int i = 0; i < t; ++i)
    {
        solve();
    }

    return 0;
}