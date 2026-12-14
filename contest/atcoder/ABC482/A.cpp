#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;

    cin >> s;
    int cnt = 0;
    for (auto c : s)
        cnt += (c == 'o');
    if (cnt & 1)
        cout << "odd" << endl;
    else
        cout << "even" << endl;

    return 0;
}