#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vi = vector<int>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vpii = vector<pii>;

#define pb push_back
#define all(x) (x).begin(), (x).end()
#define allr(x) (x).rbegin(), (x).rend()
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

const int MAXN = 1e4 + 5;
const int INF = 1e9;

int n;

vector<vpii> adj(MAXN);
vi edg_u(MAXN), edg_v(MAXN);

vi pa_node(MAXN), depth_node(MAXN), heavy(MAXN);
vi head(MAXN), pos(MAXN), val(MAXN);
int curr_pos;

vi seg(2 * MAXN);

void seg_build() {
    for (int i = n - 1; i > 0; --i) {
        seg[i] = max(seg[i << 1], seg[i << 1 | 1]);
    }
}

void seg_update(int p, int v) {
    for (seg[p += n] = v; p > 1; p >>= 1) {
        seg[p >> 1] = max(seg[p], seg[p ^ 1]);
    }
}

int seg_query(int l, int r) {
    int res = -INF;
    for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
        if (l & 1) res = max(res, seg[l++]);
        if (r & 1) res = max(res, seg[--r]);
    }
    return res;
}

int dfs(int u, int p) {
    int sz = 1, max_c_sz = 0;
    pa_node[u] = p;
    heavy[u] = -1;

    for (auto &[v, w] : adj[u]) {
        if (v == p) continue;
        depth_node[v] = depth_node[u] + 1;
        val[v] = w;
        int c_sz = dfs(v, u);
        sz += c_sz;
        if (c_sz > max_c_sz) {
            max_c_sz = c_sz;
            heavy[u] = v;
        }
    }
    return sz;
}

void decompose(int u, int h) {
    head[u] = h;
    pos[u] = curr_pos++;
    seg[n + pos[u]] = val[u];

    if (heavy[u] != -1)
        decompose(heavy[u], h);

    for (auto &[v, w] : adj[u]) {
        if (v != pa_node[u] && v != heavy[u])
            decompose(v, v);
    }
}

int query_path(int a, int b) {
    if (a == b) return 0;
    int res = -INF;

    while (head[a] != head[b]) {
        if (depth_node[head[a]] < depth_node[head[b]])
            swap(a, b);
        res = max(res, seg_query(pos[head[a]], pos[a]));
        a = pa_node[head[a]];
    }

    if (depth_node[a] > depth_node[b])
        swap(a, b);
    if (a != b)
        res = max(res, seg_query(pos[a] + 1, pos[b]));

    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        cin >> n;
        for (int i = 1; i <= n; ++i) adj[i].clear();

        for (int i = 1; i < n; ++i) {
            int u, v, w;
            cin >> u >> v >> w;
            adj[u].pb({v, w});
            adj[v].pb({u, w});
            edg_u[i] = u;
            edg_v[i] = v;
        }

        curr_pos = 0;
        depth_node[1] = 0;
        val[1] = -INF;

        dfs(1, 0);
        decompose(1, 1);
        seg_build();

        string op;
        while (cin >> op && op != "DONE") {
            if (op == "QUERY") {
                int a, b;
                cin >> a >> b;
                cout << query_path(a, b) << '\n';
            } else if (op == "CHANGE") {
                int idx, w;
                cin >> idx >> w;
                int u = edg_u[idx], v = edg_v[idx];
                int deeper = (depth_node[u] > depth_node[v]) ? u : v;
                seg_update(pos[deeper], w);
            }
        }
    }

    return 0;
}