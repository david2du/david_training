#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long ull;

const ull N = 200000 + 10;

struct Node
{
    ull l;
    ull r;
    Node *lc;
    Node *rc;
    ull sum;
    ull lazy;
    Node(ull L = 0, ull R = 0, ull s = 0, ull laz = 0) : l(L), r(R), sum(s), lazy(laz), lc(nullptr), rc(nullptr) {}
    ull len() { return r - l + 1; }
    ull mid() { return l + (r - l) / 2; }
};

inline void add(Node *node, ull l, ull r, ull k)
{
    if (l <= node->l && node->r <= r)
    {
        node->lazy += k; // 标记永久化,和为sum+路径上lazy（包括自己节点）
        return;
    }
    ull len = min(node->r, r) - max(node->l, l) + 1;
    node->sum += k * len;
    ull mid = l + (r - l) / 2;
    if (l <= (node->mid()))
    {
        if (node->lc == nullptr)
            node->lc = new Node(node->l, node->mid());
        add(node->lc, l, r, k);
    }
    if ((node->mid()) < r)
    {
        if (node->rc == nullptr)
            node->rc = new Node(node->mid() + 1, node->r);
        add(node->rc, l, r, k);
    }
}

inline ull sum(Node *node, ull l, ull r)
{
    if (node == nullptr)
        return 0;
    if (l <= node->l && node->r <= r)
        return node->sum + node->lazy * (node->len());
    ull len = min(node->r, r) - max(node->l, l) + 1;
    ull mid = l + (r - l) / 2;
    ull ans = len * (node->lazy);
    if (l <= (node->mid()))
    {
        ans += sum(node->lc, l, r);
    }
    if ((node->mid()) < r)
    {
        ans += sum(node->rc, l, r);
    }
    return ans;
}

inline void del(Node *node)
{
    if (node == nullptr)
        return;
    if (node->len() == 1)
    {
        delete node;
        return;
    }
    del(node->lc);
    del(node->rc);
    delete node;
}

int main()
{
    ull n = 0, m = 0;

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin >> n >> m;
    auto root = new Node(1, n);
    for (ull i = 0; i < m; ++i)
    {
        ull op = 0, l = 0, r = 0;

        cin >> op >> l >> r;
        if (op == 1)
        {
            ull k = 0;
            cin >> k;
            add(root, l, r, k);
        }
        else
            cout << sum(root, l, r) + (l + r) * (r - l + 1) / 2 << endl;
    }
    del(root);

    return 0;
}