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
		const double INF = 1e99;
		std::vector<std::optional<double>> d_top(2*N, std::nullopt);
		std::vector<double> d_bot(2*N, INF);
		d_top[N-1] = 0;
		for (int i = 0; i < N; i++) {
			int cnt_has = 0;
			int cnt_missing = 0;
			ld tot_has = 0;
			for (int j : adj[i]) {
				if (d_top[j]) {
					cnt_has++;
				}
			}
		}
		using ld = double;
		min_pq<std::pair<ld, int>> pq;
		pq.push({dist[2*N+0] = 0, 0});
	}

	return 0;
}
