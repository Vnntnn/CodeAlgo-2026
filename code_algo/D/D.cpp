#include <bits/stdc++.h>
using namespace std;

//
// Graph, Trajan's algorithms, Directed Acyclic Graph, Bitset
//

struct
Bitset {
	uint64_t mask[160];
	Bitset() {memset(mask, 0, sizeof(mask));}
	void set(int i) {mask[i >> 6] |= (1ULL << (i & 63));}
	bool test(int i) const {return (mask[i >> 6] >> (i & 63)) & 1;}
	void operator |= (const Bitset &o) {for(int i = 0; i < 160; ++i) mask[i] |= o.mask[i];}	
};

const int MAXN = 10005;
vector<int> adj[MAXN];
int dfs_num[MAXN], dfs_low[MAXN], timer = 0;
bool in_stack[MAXN];
vector<int> st;
int scc_id[MAXN], sz[MAXN], scc_cnt = 0;

void
tarjan(int u) {
	dfs_num[u] = dfs_low[u] = ++timer;
	st.push_back(u);
	in_stack[u] = true;
	for (int v : adj[u]) {
		if (!dfs_num[v]) {
			tarjan(v);
			dfs_low[u] = min(dfs_low[u], dfs_low[v]);	
		}
		else if (in_stack[v]) {
			dfs_low[u] = min(dfs_low[u], dfs_num[v]);
		}
	}
	if (dfs_low[u] == dfs_num[u]) {
		int v;
		do {
			v = st.back();
			st.pop_back();
			in_stack[v] = false;
			scc_id[v] = scc_cnt;
			sz[scc_cnt]++;
		} while (v != u);
		scc_cnt++;
	}
}

Bitset r[MAXN];
Bitset rr[MAXN];
vector<int> cadj[MAXN];
vector<int> rcadj[MAXN];

int
main() {
	ios_base::sync_with_stdio(0);
	cin.tie(NULL);
	
	int n, m;
	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		int u, v;
		cin >> u >> v;
		adj[u].push_back(v);				
	}
	
	// trajan every unvisited nodes
	for (int i = 0; i < n; i++) if (!dfs_num[i]) tarjan(i);

	// Build DAG of scc
	for (int u = 0; u < n; ++u) {
		for (int v : adj[u]) {
			if (scc_id[u] != scc_id[v]) {
				cadj[scc_id[u]].push_back(scc_id[v]);
			}
		}
	}

	// Rem dup edges for optimize
	for (int i = 0; i < scc_cnt; ++i) {
		sort(cadj[i].begin(), cadj[i].end());
		cadj[i].erase(unique(cadj[i].begin(), cadj[i].end()), cadj[i].end());
	}

	// top down
	for (int i = 0; i < scc_cnt; ++i) {
		r[i].set(i);
		for (int v : cadj[i]) r[i] |= r[v];
	}

	int q;
	cin >> q;
	for (int i = 0; i < q; ++i) {
		int u, v;
		cin >> u >> v;
		int cu = scc_id[u], cv = scc_id[v];
		if (cu != cv && r[cv].test(cu)) cout << "Y\n";
		else cout << "N\n";
	}

	return 0;
}
