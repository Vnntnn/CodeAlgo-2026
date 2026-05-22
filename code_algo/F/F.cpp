#include <bits/stdc++.h>
using namespace std;

//
// Heavy light trick
//

struct
f {
	int u;
	vector<int> t;
	int head;
};

int
main() {
	ios_base::sync_with_stdio(0);
	cin.tie(NULL);

	int n;
	cin >> n;
	vector<vector<int>> adj(n + 1);
	for (int i = 0; i < n - 1; i++) {
		int u, v;
		cin >> u >> v;
		adj[u].push_back(v);
	}

	// Sort child
	for (int i = 1; i <= n; i++) {
		if (adj[i].size() > 1) sort(adj[i].begin(), adj[i].end());
	}

	// Post-Order cal subtree size
	vector<int> sz(n + 1, 1);
	vector<int> o;
	o.reserve(n);
	vector<int> q;
	q.push_back(1);
	while (!q.empty()) {
		int u = q.back();
		q.pop_back();
		o.push_back(u);
		for (int v : adj[u])
			q.push_back(v);		
	}
	for (int i = n - 1; i >= 0; --i) {
		int u = o[i];
		for (int v : adj[u])
			sz[u] += sz[v];
	}

	// top down dist
	vector<int> ans(n);
	vector<f> st;
	st.reserve(n);
	vector<int> it(n);
	for (int i = 0; i < n; ++i)
		it[i] = i;
	st.push_back({1, std::move(it), 0});
	while (!st.empty()) {
		f fr = std::move(st.back());
		st.pop_back();
		int u = fr.u;
		vector<int> fta = std::move(fr.t);
		int head = fr.head;
		ans[fta.back()] = u;
		fta.pop_back();
		int k = adj[u].size();
		if (k == 0) continue;
		
		// Find heavy child
		int max_sz = -1, h_idx = -1;
		for (int i = 0; i < k; ++i) {
			int v = adj[u][i];
			if (sz[v] > max_sz) {
				max_sz = sz[v];
				h_idx = i;
			}
		}
		
		// Find max size
		int maxxl = 0;
		for (int i = 0; i < k; ++i) {
			if (i != h_idx) maxxl = max(maxxl, sz[adj[u][i]]);
		}

		vector<vector<int>> lta(k);
		for (int i = 0; i < k; ++i) {
			if (i != h_idx) lta[i].reserve(sz[adj[u][i]]);		
		}

		vector<int> hf_front;
		hf_front.reserve(maxxl);

		// Linked list for skip inactive child
		vector<int> n_ac(k);
		for (int i = 0; i < k - 1; ++i)
			n_ac[i] = i + 1;
		n_ac[k - 1] = -1;
		int hac = 0;
		// dist cord round robin till light child r ex
		for (int m = 0; m < maxxl; ++m) {
			int curr = hac, prev = -1;
			while (curr != -1) {
				int v = adj[u][curr];
				if (sz[v] > m) {
					int val = fta[head++];
					if (curr == h_idx) hf_front.push_back(val);
					else lta[curr].push_back(val);
					prev = curr;
					curr = n_ac[curr];
				}
				else {
					if (prev == -1) hac = n_ac[curr];
					else n_ac[prev] = n_ac[curr];
					curr = n_ac[curr];
				}
			}
		}
		
		int n_head = head - maxxl;
		for (int i = 0; i < maxxl; ++i) fta[n_head + i] = hf_front[i];
		
		// Push child back to stack light first
		for (int i = 0; i < k; ++i) {
			if (i != h_idx) st.push_back({adj[u][i], std::move(lta[i]), 0});
		}
		st.push_back({adj[u][h_idx], std::move(fta), n_head});
	}
	for (int i = 0; i < n; ++i) cout << ans[i] << "\n";
	return 0;
}
