#include <bits/stdc++.h>
using namespace std;

// Graph
int
main() {
	ios_base::sync_with_stdio(0);
	cin.tie(NULL);

	int n, q;
	cin >> n >> q;
	
	vector<vector<int>> a(n + 1);
	for (int i = 0; i < n - 1; i++) {
		int u, v;
		cin >> u >> v;
		a[u].push_back(v);
	}
	
	vector<double> p(n + 1, 0.0);
	p[1] = 100.0; // First start
	
	// BFS
	queue<int> b;
	b.push(1);
	
	while (!b.empty()) {
		int u = b.front();
		b.pop();
		int nc = a[u].size();
		if (nc > 0) {
			double ppc = p[u] / nc;
			for (int v : a[u]) {
				p[v] = ppc;
				b.push(v);
			}
		}
	}
	
	cout << fixed << setprecision(6) << p[q] << "\n";

	return 0;
}
