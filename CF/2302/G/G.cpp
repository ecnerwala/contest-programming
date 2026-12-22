#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, K; std::cin >> N >> K;
		std::vector<std::vector<std::pair<int, bool>>> adj(N);
		for (int e = 0; e < N-1; e++) {
			int u, v; std::cin >> u >> v; u--, v--;
			adj[u].push_back({v, 0});
			adj[v].push_back({u, 1});
		}
		std::vector<int> depth(N);
		std::vector<std::pair<int, int>> max_ch(N);
		[&](this auto&& self, int cur, int prv) -> void {
			if (prv == -1) depth[cur] = 0;
			else depth[cur] = depth[prv] + 1;
			max_ch[cur] = {depth[cur], -1};
			for (auto [nxt, _] : adj[cur]) {
				if (nxt == prv) continue;
				self(nxt, cur);
				max_ch[cur] = std::max(max_ch[cur], {max_ch[nxt].first, nxt});
			}
		}(0, -1);

		assert(N >= 2);
		std::vector<std::array<std::array<int, 2>, 2>> dp_root(N+1);
		[&](this auto&& self, int cur, int prv, std::vector<std::array<std::array<int, 2>, 2>>& v, int off) -> void {
			if (max_ch[cur].second == -1) {
				// no leaves, just update ourselves
				v[depth[cur] - off][0] = {0, 0};
				v[depth[cur] - off][1] = {0, 0};
				return;
			}
			assert(max_ch[cur].second != -1);
			{
				for (auto [nxt, d] : adj[cur]) {
					if (nxt == prv) continue;
					if (nxt == max_ch[cur].second) {
						self(nxt, cur, v, off);
					}
				}
			}
			for (auto [nxt, d] : adj[cur]) {
				if (nxt == prv) continue;
				if (nxt == max_ch[cur].second) continue;
				std::vector<std::array<std::array<int, 2>, 2>> nv(max_ch[nxt].first - depth[cur] + 1);
				self(nxt, cur, nv, depth[cur]);
				for (int z = 0; z < 2; z++) {
					for (int nz = 0; nz < 2; nz++) {
						for (int i = depth[nxt]; i <= max_ch[nxt].first; i++) {
						}
					}
				}
			}
		}(0, -1, dp_root, 0);
	}

	return 0;
}
