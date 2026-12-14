#include <bits/stdc++.h>

using namespace std;

int f[500];
inline int solve(const string &s)
{
    for (int i = 1; i < s.size(); ++i)
    {
        if (s[i] != s[i - 1])
            return i;
    }
    return s.size();
}

int main()
{
    int t = 0;

    cin >> t;
    for (int tc = 0; tc < t; ++tc)
    {
        int n = 0;
        cin >> n;
        string s;
        cin >> s;
        cout << solve(s) << endl;
    }

    return 0;
}