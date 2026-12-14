#include <bits/stdc++.h>

using namespace std;

const int N = 300000 + 10;

int on[N];

int main()
{
    int n = 0, k = 0;
    string s;

    cin >> n >> k;
    cin >> s;
    for (int i = 0; i < s.size(); ++i)
    {
        if (s[i] == '.')
        {
            on[i % k] = 1;
        }
    }
    for (int i = 1;i < k; ++i)
    {
        s += "a";
    }
    int ans = 0;
    for (int i = 0; i < n; ++i)
    {
        if ((s[i] == 'o' && s[i + k] != 'o') )
            ++ans;
    }
    cout << ans << endl;

    return 0;
}