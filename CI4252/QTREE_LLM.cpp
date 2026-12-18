#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct LinkCutTree {
    vector<array<int, 2>> ch;
    vector<int> p, val, mx, stk;
    vector<bool> rev;

    LinkCutTree(int size)
        : ch(size + 1, {0, 0}),
          p(size + 1, 0),
          val(size + 1, -INF),
          mx(size + 1, -INF),
          stk(size + 1, 0),
          rev(size + 1, false) {}

    bool is_root(int x) const {
        return p[x] == 0 || (ch[p[x]][0] != x && ch[p[x]][1] != x);
    }

    void pull(int x) {
        mx[x] = max({val[x], mx[ch[x][0]], mx[ch[x][1]]});
    }

    void push(int x) {
        if (!rev[x]) return;
        swap(ch[x][0], ch[x][1]);
        if (ch[x][0]) rev[ch[x][0]] = !rev[ch[x][0]];
        if (ch[x][1]) rev[ch[x][1]] = !rev[ch[x][1]];
        rev[x] = false;
    }

    void rotate(int x) {
        int y = p[x], z = p[y];
        int k = (ch[y][1] == x);
        if (!is_root(y)) ch[z][ch[z][1] == y] = x;
        p[x] = z;

        ch[y][k] = ch[x][k ^ 1];
        if (ch[x][k ^ 1]) p[ch[x][k ^ 1]] = y;

        ch[x][k ^ 1] = y;
        p[y] = x;

        pull(y);
        pull(x);
    }

    void splay(int x) {
        int top = 0;
        stk[top++] = x;
        for (int curr = x; !is_root(curr); curr = p[curr]) {
            stk[top++] = p[curr];
        }
        while (top > 0) push(stk[--top]);

        while (!is_root(x)) {
            int y = p[x], z = p[y];
            if (!is_root(y)) {
                if ((ch[y][1] == x) == (ch[z][1] == y)) rotate(y);
                else rotate(x);
            }
            rotate(x);
        }
    }

    void access(int x) {
        for (int y = 0, curr = x; curr; y = curr, curr = p[curr]) {
            splay(curr);
            ch[curr][1] = y;
            pull(curr);
        }
        splay(x);
    }

    void make_root(int x) {
        access(x);
        rev[x] = !rev[x];
        push(x);
    }

    void link(int u, int v) {
        make_root(u);
        p[u] = v;
    }

    void update(int x, int w) {
        splay(x);
        val[x] = w;
        pull(x);
    }

    int query(int u, int v) {
        if (u == v) return 0;
        make_root(u);
        access(v);
        return mx[v];
    }
};

void solve() {
    int n;
    if (!(cin >> n)) return;

    // Nodos 1..n son los vértices reales (peso -INF).
    // Nodos n+1..2n-1 representan las aristas 1..n-1.
    LinkCutTree lct(2 * n);

    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        int edge_node = n + i;
        lct.val[edge_node] = lct.mx[edge_node] = w;
        lct.link(u, edge_node);
        lct.link(edge_node, v);
    }

    string op;
    while (cin >> op && op != "DONE") {
        if (op == "QUERY") {
            int a, b;
            cin >> a >> b;
            cout << lct.query(a, b) << '\n';
        } else if (op == "CHANGE") {
            int idx, w;
            cin >> idx >> w;
            lct.update(n + idx, w);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) solve();
    }
    return 0;
}