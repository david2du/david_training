#include <bits/stdc++.h>

using namespace std;

int main()
{
    int n = 0;
    string s;
    cin >> n >> s;
    for (auto v : s)
    {
        if (v == 'A')
            cout << "Alpha ";
        else if (v == 'B')
            cout << "Bravo ";
        else
            cout << "Charlie ";
    }
    cout << endl;

    return 0;
}