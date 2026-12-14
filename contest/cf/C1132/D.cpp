#include <bits/stdc++.h>

using namespace std;

const int N = 200000 + 10;
int a[N];

bitset<N + 100> np;
vector<int> pme;

inline void init()
{
    for (int i = 2; i < (N + 100); ++i)
    {
        if (!np[i])
        {
            pme.push_back(i);
            // cout << i << endl;
        }
        for (auto p : pme)
        {
            if (p * i >= (N + 100))
                break;
            np[i * p] = true;
            if (i % p == 0)
                break;
        }
    }
}

inline void solve()
{
    int n = 0;

    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        cout << *upper_bound(pme.begin(), pme.end(), a[i]) << " ";
    }
    cout << endl;
}

int main()
{
    int t = 0;

    cin >> t;
    init();
    for (int i = 0; i < t; ++i)
    {
        solve();
    }

    return 0;
}