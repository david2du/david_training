#include <bits/stdc++.h>

using namespace std;

int main()
{
    int t = 0;

    cin >> t;
    for (int i = 0; i < t; ++i)
    {
        int n = 0;
        cin >> n;
        cout << (n / 2) * (n - n / 2) << endl;
    }

    return 0;
}