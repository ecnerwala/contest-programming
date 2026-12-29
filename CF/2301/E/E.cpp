#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		std::vector<int> A(N);
		for (auto& a : A) std::cin >> a;
		std::vector<std::vector<int>> adj(N);
		for (int e = 0; e < M; e++) {
			int u, v; std::cin >> u >> v; u--, v--;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}
		std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
		std::vector<int> dist(N, -1);
		int MX = *std::max_element(A.begin(), A.end());
		for (int i = 0; i < N; i++) {
			if (A[i] == MX) {
				pq.push({dist[i] = 0, i});
			}
		}
		while (!pq.empty()) {
			auto [d, cur] = pq.top(); pq.pop();
			assert(d >= dist[cur]);
			if (d != dist[cur]) continue;
			for (int nxt : adj[cur]) {
				int nd = std::max(d+1, MX - A[nxt]);
				if (dist[nxt] == -1 || nd < dist[nxt]) {
					pq.push({dist[nxt] = nd, nxt});
				}
			}
		}
		std::cout << *std::max_element(dist.begin(), dist.end()) << '\n';
	}

	return 0;
}
