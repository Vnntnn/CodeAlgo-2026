#include <bits/stdc++.h>
using namespace std;

//
// Full 2d RMQ, uint16 packing, flatten cache blocks, offline decomposition, or bit-packed RMQ 
//

static const int H = 1001;
static const int S = 1024;
static const int LOG = 10;
static const int SHIFT = 1000;
static const int INF = 2e9;
 
inline int
floor_div2(int x) {
	return x >= 0 ? x / 2 : (x - 1) / 2;
}

inline int
ceil_div2(int x) { 
	return x >= 0 ? (x + 1) / 2 : x / 2;
}
 
struct
Node {
    int base = 0, len = 0, lg = -1;
    int off[LOG]{};
    vector<int> mx, mn;
};
 
struct
LayerTree {
    Node t[2 * S];
};
 
static int lg2_[H + 1];
static int rowL[2][H], rowR[2][H], rowLen[2][H];
static vector<int> rowMax[2][H], rowMin[2][H];
static LayerTree tree[2];
 
inline int
get_raw_max(const Node& nd, int globalB) {
    if (nd.len == 0 || globalB < nd.base || globalB >= nd.base + nd.len) return -1;
    return nd.mx[globalB - nd.base];
}
 
inline int
get_raw_min(const Node& nd, int globalB) {
    if (nd.len == 0 || globalB < nd.base || globalB >= nd.base + nd.len) return INF;
    return nd.mn[globalB - nd.base];
}
 
void
finalize_node(Node &nd) {
    if (nd.len <= 0) {
        nd.len = 0;
        nd.lg = -1;
        nd.mx.clear();
        nd.mn.clear();
        return;
    }
 
    nd.lg = lg2_[nd.len];
    int total = 0;
    for (int k = 0; k <= nd.lg; ++k) {
        nd.off[k] = total;
        total += nd.len - (1 << k) + 1;
    }
 
    nd.mx.resize(total);
    nd.mn.resize(total);
 
    for (int k = 1; k <= nd.lg; ++k) {
        int prev = nd.off[k - 1];
        int cur = nd.off[k];
        int span = 1 << (k - 1);
        int outLen = nd.len - (1 << k) + 1;
        for (int i = 0; i < outLen; ++i) {
            nd.mx[cur + i] = max(nd.mx[prev + i], nd.mx[prev + i + span]);
            nd.mn[cur + i] = min(nd.mn[prev + i], nd.mn[prev + i + span]);
        }
    }
}
 
void
build_layer(int g) {
    for (int i = 0; i < S; ++i) {
        int idx = S + i;
        Node &nd = tree[g].t[idx];
 
        if (i < H && rowLen[g][i] > 0) {
            nd.base = rowL[g][i];
            nd.len = rowLen[g][i];
            nd.mx = rowMax[g][i];
            nd.mn = rowMin[g][i];
            finalize_node(nd);
        } else {
            nd.base = 0;
            nd.len = 0;
            nd.lg = -1;
            nd.mx.clear();
            nd.mn.clear();
        }
    }
 
    for (int idx = S - 1; idx >= 1; --idx) {
        Node &nd = tree[g].t[idx];
        Node &L = tree[g].t[idx << 1];
        Node &R = tree[g].t[idx << 1 | 1];
 
        if (L.len == 0 && R.len == 0) {
            nd.base = 0;
            nd.len = 0;
            nd.lg = -1;
            nd.mx.clear();
            nd.mn.clear();
            continue;
        }
 
        int leftB = (L.len ? L.base : INT_MAX);
        int rightB = (R.len ? R.base : INT_MAX);
        int leftE = (L.len ? L.base + L.len - 1 : INT_MIN);
        int rightE = (R.len ? R.base + R.len - 1 : INT_MIN);
 
        nd.base = min(leftB, rightB);
        int end = max(leftE, rightE);
        nd.len = end - nd.base + 1;
 
        nd.mx.assign(nd.len, -1);
        nd.mn.assign(nd.len, INF);
 
        for (int pos = 0; pos < nd.len; ++pos) {
            int b = nd.base + pos;
            nd.mx[pos] = max(get_raw_max(L, b), get_raw_max(R, b));
            nd.mn[pos] = min(get_raw_min(L, b), get_raw_min(R, b));
        }
 
        finalize_node(nd);
    }
}
 
inline pair<int,int>
query_node(const Node &nd, int c1, int c2) {
    if (nd.len == 0) return {-1, INF};
 
    int L = max(c1, nd.base);
    int R = min(c2, nd.base + nd.len - 1);
    if (L > R) return {-1, INF};
 
    int w = R - L + 1;
    int k = lg2_[w];
    int span = 1 << k;
    int p1 = L - nd.base;
    int p2 = R - nd.base - span + 1;
 
    int mx = max(nd.mx[nd.off[k] + p1], nd.mx[nd.off[k] + p2]);
    int mn = min(nd.mn[nd.off[k] + p1], nd.mn[nd.off[k] + p2]);
    return {mx, mn};
}
 
inline pair<int,int>
query_layer(int g, int r1, int r2, int c1, int c2) {
    int mx = -1, mn = INF;
 
    for (int l = r1 + S, r = r2 + S; l <= r; l >>= 1, r >>= 1) {
        if (l & 1) {
            auto t = query_node(tree[g].t[l], c1, c2);
            mx = max(mx, t.first);
            mn = min(mn, t.second);
            ++l;
        }
        if (!(r & 1)) {
            auto t = query_node(tree[g].t[r], c1, c2);
            mx = max(mx, t.first);
            mn = min(mn, t.second);
            --r;
        }
    }
 
    return {mx, mn};
}
 
int
main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    lg2_[1] = 0;
    for (int i = 2; i <= H; ++i) lg2_[i] = lg2_[i >> 1] + 1; 
    int n, m, q;
    cin >> n >> m >> q;

    for (int g = 0; g < 2; ++g) {
        for (int a = 0; a < H; ++a) {
            if (g == 0) {
                rowL[g][a] = max(501 - a, a + 500 - m);
                rowR[g][a] = min(n + 500 - a, a + 499);
            } else {
                rowL[g][a] = max(500 - a, a + 500 - m);
                rowR[g][a] = min(n + 499 - a, a + 499);
            }
 
            rowL[g][a] = max(rowL[g][a], 0);
            rowR[g][a] = min(rowR[g][a], 1000);
            rowLen[g][a] = max(0, rowR[g][a] - rowL[g][a] + 1);
 
            rowMax[g][a].assign(rowLen[g][a], -1);
            rowMin[g][a].assign(rowLen[g][a], INF);
        }
    }
 
    for (int r = 1; r <= n; ++r) {
        for (int c = 1; c <= m; ++c) {
            int val;
            cin >> val;
 
            int u = r + c;
            int v = r - c + SHIFT;
            int g = u & 1;
 
            int a = (g == 0 ? u / 2 : (u - 1) / 2);
            int b = (g == 0 ? v / 2 : (v - 1) / 2);
 
            int pos = b - rowL[g][a];
            rowMax[g][a][pos] = val;
            rowMin[g][a][pos] = val;
        }
    }
 
    for (int g = 0; g < 2; ++g) build_layer(g);
 
    while (q--) {
        int x, y, p;
        cin >> x >> y >> p;
 
        int maxR = max({
            (x - 1) + (y - 1),
            (n - x) + (y - 1),
            (x - 1) + (m - y),
            (n - x) + (m - y)
        });
 
        int u0 = x + y;
        int v0 = x - y + SHIFT;
 
        int lo = 0, hi = maxR, ans = 0;
 
        while (lo <= hi) {
            int mid = (lo + hi) >> 1; 
            int globalMax = -1;
            int globalMin = INF;
 
            for (int g = 0; g < 2; ++g) {
                int u1, u2, v1, v2;
 
                if (g == 0) {
                    u1 = ceil_div2(u0 - mid);
                    u2 = floor_div2(u0 + mid);
                    v1 = ceil_div2(v0 - mid);
                    v2 = floor_div2(v0 + mid);
                } else {
                    u1 = ceil_div2(u0 - mid - 1);
                    u2 = floor_div2(u0 + mid - 1);
                    v1 = ceil_div2(v0 - mid - 1);
                    v2 = floor_div2(v0 + mid - 1);
                }
 
                u1 = max(u1, 0);
                u2 = min(u2, 1000);
                v1 = max(v1, 0);
                v2 = min(v2, 1000);
                if (u1 > u2 || v1 > v2) continue; 

                auto res = query_layer(g, u1, u2, v1, v2);
                globalMax = max(globalMax, res.first);
                globalMin = min(globalMin, res.second);
            }
 
            if (globalMax - globalMin <= p) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        cout << ans << '\n';
    } 

    return 0;
}
