#include <bits/stdc++.h>
using namespace std;

struct Node
{
    bool end;
    int chd[26];
    int fail;
    int sz;

    unsigned int pre;

    Node()
    {
        end = false;
        fail = 0;
        memset(chd, 0, sizeof(chd));
        sz = 0;
        pre = 0;
    }
    Node(int S)
    {
        end = false;
        fail = 0;
        memset(chd, 0, sizeof(chd));
        sz = S;
        pre = 0;
    }
};
vector<Node> trie;

const int N = 30;
int n;
string mode[N];

int solve(const char *s)
{
    unsigned int endp = 1;
    int now = 0;
    int last = 0;
    int sz = strlen(s);
    for (int i = 0; i < sz; ++i)
    {
        int c = s[i] - 'a';
        now = trie[now].chd[c];
        endp <<= 1;
        if (endp & trie[now].pre)
        {
            endp++;
            last = i + 1;
        }
    }
    return last;
}

void build_fail()
{
    queue<int> q;
    for (int i = 0; i < 26; ++i)
        if (trie[0].chd[i])
        {
            q.push(trie[0].chd[i]);
            // if (trie[trie[0].chd[i]].end)
            //     trie[trie[0].chd[i]].pre = (1 << 1);
        }
    while (!q.empty())
    {
        int now = q.front();
        q.pop();

        trie[now].pre = trie[trie[now].fail].pre;
        if (trie[now].end)
            trie[now].pre += (1 << trie[now].sz);

        for (int i = 0; i < 26; ++i)
        {
            if (trie[now].chd[i])
            {
                trie[trie[now].chd[i]].fail = trie[trie[now].fail].chd[i];
                // trie[trie[now].chd[i]].pre = trie[trie[trie[now].chd[i]].fail].pre;
                // if (trie[trie[now].chd[i]].end)
                //     trie[trie[now].chd[i]].pre += (1 << trie[trie[now].chd[i]].sz);
                q.push(trie[now].chd[i]);
            }
            else
                trie[now].chd[i] = trie[trie[now].fail].chd[i];
        }
    }
}

void build()
{
    trie.push_back(Node());

    for (int i = 0; i < n; ++i)
    {
        auto &s = mode[i];
        int now = 0;
        for (auto c : s)
        {
            if (trie[now].chd[c - 'a'])
                now = trie[now].chd[c - 'a'];
            else
            {
                trie[now].chd[c - 'a'] = trie.size();
                trie.push_back(Node(trie[now].sz + 1));
                now = trie.size() - 1;
            }
        }
        trie[now].end = true;
    }
    build_fail();
}

char tmp[2000000 + 10];
int main()
{
    int m = 0;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> mode[i];
    build();

    for (int i = 0; i < m; ++i)
    {
        scanf("%s", &tmp);
        cout << solve(tmp) << endl;
    }

    return 0;
}