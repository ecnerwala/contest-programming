#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N, M; std::cin >> N >> M;

	struct par_t {
		int p;
		int diff;
	};
	std::vector<par_t> par(N, {-1, 0});
	auto get_par = [&](int& a, int& d) -> void {
		while (par[a].p >= 0) {
			int p = par[a].p;
			if (par[p].p >= 0) {
				par[a].diff += par[p].diff;
				par[a].p = par[p].p;
			}
			d += par[a].diff;
			a = par[a].p;
		}
	};

	bool good = true;
	// does the equivalent of par[a] = {b, d};
	auto merge = [&](int a, int b, int d) -> void {
		d = -d;
		get_par(a, d);
		d = -d;
		get_par(b, d);
		// now, we want par[a] = {b, d}
		if (a == b) {
			if (d) good = false;
			return;
		}
		if (par[a].p < par[b].p) {
			std::swap(a, b);
			d = -d;
		}
		par[b].p += par[a].p;
		par[a] = {b, d};
	};

	for (int e = 0; e < M; e++) {
		int u, v, a, b; std::cin >> u >> v >> a >> b;
		u--, v--;
		// a == 0 means first op == v
		// b == 0 means last op == u
		// then cnt[u] == cnt[v] + a - b
		merge(u, v, a - b);
	}
	if (good) {
		std::vector<int> mi(N, 0);
		for (int i = 0; i < N; i++) {
			int a = i;
			int d = 0;
			get_par(a, d);
			mi[a] = std::min(mi[a], d);
		}
		int64_t ans = 0;
		for (int i = 0; i < N; i++) {
			int a = i;
			int d = 0;
			get_par(a, d);
			ans += d - mi[a];
		}
		std::cout << ans << '\n';
	} else {
		std::cout << -1 << '\n';
	}

	return 0;
}
