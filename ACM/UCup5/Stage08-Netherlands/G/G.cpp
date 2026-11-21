#include <bits/stdc++.h>
#include <cassert>

template <typename T> using min_pq = std::priority_queue<T, std::vector<T>, std::greater<T>>;

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N, M, K; std::cin >> N >> M >> K;
	std::vector<int> boats(N);
	for (int z = 0; z < K; z++) {
		int b, s; std::cin >> b >> s; b--;
		assert(s > 0);
		assert(!boats[b]);
		boats[b] = s;
	}
	assert(boats[0]);
	std::vector<std::vector<std::pair<int, int>>> adj(N);
	for (int e = 0; e < M; e++) {
		int u, v, w; std::cin >> u >> v >> w; u--, v--;
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}

	min_pq<std::tuple<int64_t, int, int>> pq;
	const int64_t INF = 8e18;
	std::vector<int64_t> dist(N, INF);
	std::vector<int> speed_at(N);
	pq.push({0, boats[0], 0});
	while (!pq.empty()) {
		auto [t, s, cur] = pq.top(); pq.pop();
		assert(t >= dist[cur]);
	}

	return 0;
}
