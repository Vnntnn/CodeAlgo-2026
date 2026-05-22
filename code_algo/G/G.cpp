#include <bits/stdc++.h>
using namespace std;

//
// DP with Fenwick Tree
//

static const long long MOD = 1e9 + 7;

struct
Node {
	int len;
	long long cnt;
};

Node
mergeNode(const Node &a, const Node &b) {
	if (a.len != b.len) return (a.len > b.len ? a : b);
	return {a.len, (a.cnt + b.cnt) % MOD};
};

struct
Fenwick {
	int n;
	vector<Node> bit;
	Fenwick (int n) : n(n), bit(n + 1, {0, 0}) {};
	void update(int idx, Node val) {
		for (; idx <= n; idx += idx & -idx) bit[idx] = mergeNode(bit[idx], val); 
	}

	Node query(int idx) const {
		Node res{0, 0};
		for (; idx > 0; idx -= idx & -idx) res = mergeNode(res, bit[idx]);
		return res;
	}
};

int
main() {
	ios_base::sync_with_stdio(0);
	cin.tie(NULL);
	
	int n;
	cin >> n;
	vector<long long> a(n), cmp;
	for (int i = 0; i < n; ++i) {
		cin >> a[i];
		cmp.push_back(a[i]);
	}

	sort(cmp.begin(), cmp.end());
	cmp.erase(unique(cmp.begin(), cmp.end()), cmp.end());
	Fenwick fw((int) cmp.size());
	
	for (int i = 0; i < n; ++i) {
		int pos = lower_bound(cmp.begin(), cmp.end(), a[i]) - cmp.begin() + 1;
		Node bn = fw.query(pos - 1);
		int nl = bn.len + 1;
		long long ncnt = (bn.len == 0 ? 1 : bn.cnt);
		fw.update(pos, {nl, ncnt});
	}

	Node ans = fw.query((int) cmp.size());
	cout << ans.len << ' ' << ans.cnt % MOD << "\n";
	return 0;
}
