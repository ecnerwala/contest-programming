#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		// We kinda just want to bubble sort?
		std::array<std::vector<std::array<int, 2>>, 2> edges;
		for (auto& e : edges) {
			e.resize(M);
			for (auto& [x, y] : e) {
				std::cin >> x >> y; x--, y--;
			}
		}
		std::array<std::vector<int>, 2> rank;
		std::vector<int> inds;
		for (int z = 0; z < 2; z++) {
			std::vector<std::vector<int>> adj(N);
			std::vector<int> in_deg(N);
			for (auto& [x, y] : edges[z]) {
				adj[x].push_back(y);
				in_deg[y]++;
			}
			std::vector<int> q; q.reserve(N);
			for (int i = 0; i < N; i++) if (!in_deg[i]) q.push_back(i);
			for (int it = 0; it < int(q.size()); it++) {
				int i = q[it];
				for (int j : adj[i]) {
					if (!--in_deg[j]) q.push_back(j);
				}
			}
			assert(int(q.size()) == N);
			rank[z].resize(N);
			for (int i = 0; i < N; i++) {
				rank[z][q[i]] = i;
			}
		}
		std::vector<std::pair<std::array<int, 2>, std::array<int, 2>>> ops; ops.reserve(M);
		for (int e = 0; e < M; e++) {
			auto a = edges[0][e];
			auto b = edges[1][e];
			if (a == b) continue;
			assert(a[0] == b[1] && a[1] == b[0]);
			assert(rank[0][a[0]] < 0);
			ops.push_back({{rank[0][a[1]], -rank[1][a[1]]}, a});
		}
		std::sort(ops.begin(), ops.end());
		std::cout << ops.size() << '\n';
		for (auto [_, o] : ops) {
			std::cout << o[0]+1 << ' ' << o[1]+1 << '\n';
		}
	}

	return 0;
}
