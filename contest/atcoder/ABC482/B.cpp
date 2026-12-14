#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s[5];

    for (int i = 0; i < 5; ++i)
        cin >> s[i];
    int ans = INT_MAX;
    for (int i = 0; i < 5; ++i)
    {
        int cnt = 0;
        for (int j = 0; j < 5; ++j)
            cnt += (s[i][j] == 'o');
        ans = min(ans, 5 - cnt);
    }
    for (int i = 0; i < 5; ++i)
    {
        int cnt = 0;
        for (int j = 0; j < 5; ++j)
            cnt += (s[j][i] == 'o');
        ans = min(ans, 5 - cnt);
    }
    int c1 = 0, c2 = 0;
    for (int i = 0; i < 5; i++)
    {
        c1 += (s[i][i] == 'o');
        c2 += (s[i][4 - i] == 'o');
    }
    ans = min(ans, min(5 - c1, 5 - c2));
    cout << ans << endl;

    return 0;
}