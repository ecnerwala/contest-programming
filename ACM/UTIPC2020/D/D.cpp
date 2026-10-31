#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);

	int64_t V, X, M; cin >> V >> X >> M;
	V -= X; if (V < 0) V += M;
	assert(0 <= V && V < M);

	std::optional<pair<int64_t, int64_t>> ans;
	for (int64_t q = 1; q < M; q++) {
		if (q % M == 0) continue;
		int64_t p = (V * q) % M;
		if (p >= q) continue;
		p += X * q;
		if (p >= M) continue;
		pair<int64_t, int64_t> cnd(p, q);
		if (!ans) ans = cnd;
		else ans = min(*ans, cnd);
	}

	if (ans) {
		cout << ans->first << ' ' << ans->second << '\n';
	} else {
		cout << -1 << '\n';
	}

	return 0;
}
