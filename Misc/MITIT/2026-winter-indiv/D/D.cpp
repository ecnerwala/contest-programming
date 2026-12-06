#include <bits/stdc++.h>
#include <cassert>

template <typename T> using min_pq = std::priority_queue<T, std::vector<T>, std::greater<T>>;
int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		std::vector<std::vector<int>> adj(N);
		for (int z = 0; z < M; z++) {
			int u, v; std::cin >> u >> v; u--, v--;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}
		using ld = double;
		const ld INF = 1e99;
		std::vector<std::optional<ld>> d_top(N, std::nullopt);
		std::vector<ld> d_bot(N, INF);
		std::vector<ld> tot_has(N, 0);
		std::vector<int> cnt_has(N, 0);
		std::vector<bool> vis(N, false);
		d_top[N-1] = 0;
		min_pq<std::pair<ld, int>> pq;
		auto update_cnds = [&](int i) -> void {
			int cnt_has = 0;
			int cnt_missing = 0;
			ld tot_has = 0;
			for (int j : adj[i]) {
				if (d_top[j]) {
					cnt_has++;
					tot_has += *d_top[j];
				} else {
					cnt_missing++;
				}
			}
			ld cnd = (tot_has + (cnt_has + cnt_missing)) / cnt_has;
			if (cnd < d_bot[i]) {
				pq.push({d_bot[i] = cnd, i});
			}
		};
		for (int i = 0; i < N; i++) {
			update_cnds(i);
		}
		while (!pq.empty()) {
			auto [v, i] = pq.top(); pq.pop();
			if (vis[i]) continue;
			vis[i] = true;
			for (int j : adj[i]) {
			}
		}
	}

	return 0;
}
