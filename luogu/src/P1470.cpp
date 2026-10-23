#include <bits/stdc++.h>
using namespace std;

const int N = 200000 + 10;
bitset<N> endp;

struct Node
{
    bool end;
    int chd[26];
    int fail;
    int sz;

    Node()
    {
        end = false;
        fail = 0;
        memset(chd, 0, sizeof(chd));
        sz = 0;
    }
    Node(int S)
    {
        end = false;
        fail = 0;
        memset(chd, 0, sizeof(chd));
        sz = S;
    }
};
vector<Node> trie;

int solve(const string &s)
{
    endp[0] = true;
    int now = 0;
    int last = 0;
    for (int i = 0; i < s.size(); ++i)
    {
        int c = s[i] - 'A';
        now = trie[now].chd[c];
        int tmp = now;
        while (tmp)
        {
            if (trie[tmp].end && endp[i - trie[tmp].sz + 1])
            {
                endp[i + 1] = true;
                last = i + 1;
                break;
            }
            tmp = trie[tmp].fail;
        }
    }
    return last;
}

void build_fail()
{
    queue<int> q;
    for (int i = 0; i < 26; ++i)
        if (trie[0].chd[i])
            q.push(trie[0].chd[i]);
    while (!q.empty())
    {
        int now = q.front();
        q.pop();
        for (int i = 0; i < 26; ++i)
        {
            if (trie[now].chd[i])
            {
                trie[trie[now].chd[i]].fail = trie[trie[now].fail].chd[i];
                q.push(trie[now].chd[i]);
            }
            else
                trie[now].chd[i] = trie[trie[now].fail].chd[i];
        }
    }
}

void build(const vector<string> &v)
{
    trie.push_back(Node());

    for (auto s : v)
    {
        int now = 0;
        for (auto c : s)
        {
            if (trie[now].chd[c - 'A'])
                now = trie[now].chd[c - 'A'];
            else
            {
                trie[now].chd[c - 'A'] = trie.size();
                trie.push_back(Node(trie[now].sz + 1));
                now = trie.size() - 1;
            }
        }
        trie[now].end = true;
    }
    build_fail();
}

void input(vector<string> &v, string &s)
{
    string tmp;
    while (true)
    {
        cin >> tmp;
        if (tmp == ".")
            break;
        v.push_back(tmp);
    }
    // cin >> s;
    while (cin >> tmp)
        s += tmp;
    // cout << s << endl;
}

int main()
{
    vector<string> v;
    string s;

    // freopen("P1470_3.in", "r", stdin);

    input(v, s);
    build(v);
    cout << solve(s) << endl;

    return 0;
}