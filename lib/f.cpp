#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MAXN = 200005;

int n, q;
vector<int> adj[MAXN];
ll val[MAXN];
int tin[MAXN], tout[MAXN], timer = 0;
ll flat[MAXN];
int parent[MAXN];

// ---- DFS to flatten the tree ----
void dfs(int u, int p) {
    parent[u] = p;
    tin[u] = ++timer;
    flat[timer] = val[u];
    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
    }
    tout[u] = timer;  // end of subtree of u
}

// ---- Segment Tree ----
struct SegTree {
    int n;
    vector<ll> seg;

    SegTree(int n=0) {
        this->n = n;
        seg.assign(4*n + 5, 0);
    }

    void build(int idx, int l, int r) {
        if (l == r) {
            seg[idx] = flat[l];
            return;
        }
        int mid = (l + r) / 2;
        build(idx*2, l, mid);
        build(idx*2+1, mid+1, r);
        seg[idx] = seg[idx*2] + seg[idx*2+1];
    }

    void update(int idx, int l, int r, int pos, ll val) {
        if (l == r) {
            seg[idx] = val;
            return;
        }
        int mid = (l + r) / 2;
        if (pos <= mid) update(idx*2, l, mid, pos, val);
        else update(idx*2+1, mid+1, r, pos, val);
        seg[idx] = seg[idx*2] + seg[idx*2+1];
    }

    ll query(int idx, int l, int r, int ql, int qr) {
        if (qr < l || ql > r) return 0;
        if (ql <= l && r <= qr) return seg[idx];
        int mid = (l + r) / 2;
        return query(idx*2, l, mid, ql, qr)
             + query(idx*2+1, mid+1, r, ql, qr);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> val[i];
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    dfs(1, 0);

    SegTree seg(n);
    seg.build(1, 1, n);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int s; ll x;
            cin >> s >> x;
            seg.update(1, 1, n, tin[s], x);
        } else {
            int s;
            cin >> s;
            cout << seg.query(1, 1, n, tin[s], tout[s]) << "\n";
        }
    }

    return 0;
}