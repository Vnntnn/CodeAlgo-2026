#include <bits/stdc++.h>
using namespace std;

//
// DSU, Sweep Line
//

struct
Panel {
	int id;
	int sx, ex;
	int sy, ey;
	int h;
};

const int OFFSET = 505;
const int MAX_COORD = 11050;
int dsu[MAX_COORD];

int
findDSU(int i) {
	if (dsu[i] == i) return i;
	return dsu[i] = findDSU(dsu[i]);
}

int
main() {
	ios_base::sync_with_stdio(0);
	cin.tie(NULL);

	int n;
	cin >> n;
	vector<Panel> p(n);
	int min_x = MAX_COORD, max_x = 0;
	for (int i = 0; i < n; ++i) {
		int x, y, h, d;
		cin >> x >> y >> h >> d;
		int dh = d / 2;
		p[i].id = i;
		p[i].h = h;
		
		p[i].sx = x - dh + OFFSET; p[i].ex = x + dh + OFFSET;
		p[i].sy = y - dh + OFFSET; p[i].ey = y + dh + OFFSET;

		if (p[i].sx < min_x) min_x = p[i].sx;
		if (p[i].ex > max_x) max_x = p[i].ex;
	}
	sort(p.begin(), p.end(), [](const Panel &a, const Panel &b) {return a.h > b.h;});
	
	vector<bool> vs(n, false);
	for (int x = min_x; x <= max_x; ++x) {
		for (int i = 0; i < MAX_COORD; ++i) dsu[i] = i;
		for (const auto &panel : p) {
			if (x >= panel.sx && x <= panel.ex) {
				int curr = findDSU(panel.sy);
				while (curr <= panel.ey) {
					vs[panel.id] = true;
					dsu[curr] = findDSU(curr + 1);
					curr = dsu[curr];
				}
			}
		}
 	}

	int cnt = 0;
	for (int i = 0; i < n; ++i) if (vs[i]) cnt++;
	cout << cnt << "\n";
	return 0;
}
