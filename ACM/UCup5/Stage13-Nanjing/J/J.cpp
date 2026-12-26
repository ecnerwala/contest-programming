#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M, K; std::cin >> N >> M >> K;
		assert(1 <= K && K <= M);
		const int V = 2*N-1;
		std::vector<std::vector<int>> adj(V);
		for (int e = N; e < 2*N-1; e++) {
			int u, v; std::cin >> u >> v; u--, v--;
			adj[u].push_back(e);
			adj[v].push_back(e);
			adj[e].push_back(u);
			adj[e].push_back(v);
		}
		std::vector<std::vector<int>> givens(V);
		for (int m = 0; m < M; m++) {
			int x, r; std::cin >> x >> r; x--;
			givens[x].push_back(2*r);
		}

		std::vector<int> weight(V);
		[&](this auto&& self, int cur, int prv) -> int {
			int w = 0;
			int sz = 1;
			for (int nxt : adj[cur]) {
				if (nxt == prv) continue;
				int ch = self(nxt, cur);
				w ^= ch;
				sz += ch;
			}
			w ^= sz;
			assert(w & 1);
			weight[cur] = 31 - __builtin_clz(w);
			return sz;
		}(0, -1);

		std::vector<std::vector<int>> circs(2*V);
		std::vector<std::vector<int>> pts(2*V);
		std::vector<std::vector<std::pair<int, int>>> rts(V);

		int nxt_circ = 0;

		for (int center = 0; center < V; center++) {
			int w = weight[center];
			int center_circ = nxt_circ++;
			if (center < N) {
				pts[center_circ].push_back(0);
			}
			for (int r : givens[center]) {
				circs[center_circ].push_back(r);
			}
			rts[center].push_back({center_circ, 0});
			for (int sub_rt : adj[center]) {
				if (weight[sub_rt] > w) continue;
				assert(weight[sub_rt] != w);
				int sub_rt_circ = nxt_circ++;
				[&](this auto&& self, int cur, int prv, int d) -> void {
					rts[cur].push_back({center_circ, d});
					rts[cur].push_back({~sub_rt_circ, d});
					if (cur < N) {
						pts[center_circ].push_back(d);
						pts[sub_rt_circ].push_back(d);
					}
					for (int r : givens[cur]) {
						if (r >= d) {
							circs[center_circ].push_back(r - d);
							circs[sub_rt_circ].push_back(r - d);
						}
					}
					for (int nxt : adj[cur]) {
						if (nxt == prv) continue;
						if (weight[nxt] > w) continue;
						assert(weight[nxt] != w);
						self(nxt, cur, d+1);
					}
				}(sub_rt, center, 1);
			}
		}
		for (auto& c : circs) {
			std::sort(c.begin(), c.end());
		}
		for (auto& c : pts) {
			std::sort(c.begin(), c.end());
		}

		int ans = 0;
		[&](this auto&& self, int cur, int prv, int prv_val) -> void {
			//std::cerr << "cur " << cur << '\n';
			//for (auto [circ, d] : rts[cur]) { std::cerr << circ << ' ' << d << ": "; for (auto v : circs[std::max(circ, ~circ)]) std::cerr << v << ' '; std::cerr << '\n'; }
			int mi = -1, ma = V;
			if (prv != -1) {
				mi = std::max(prv_val - 1, -1);
				ma = std::min(prv_val + 2, V);
			}
			while (ma - mi > 1) {
				int md = (mi + ma) / 2;
				int cnt = 0;
				for (auto [circ, d] : rts[cur]) {
					int w = 1;
					if (circ < 0) {
						circ = ~circ;
						w = -1;
					}
					cnt += w * int(circs[circ].end() - std::lower_bound(circs[circ].begin(), circs[circ].end(), md + d));
				}
				//std::cerr << cur << ' ' << md << ' ' << cnt << '\n';
				if (cnt >= K) mi = md;
				else ma = md;
			}
			//std::cerr << cur << ' ' << mi << '\n';
			if (mi >= 0) {
				int cnt = 0;
				for (auto [circ, d] : rts[cur]) {
					int w = 1;
					if (circ < 0) {
						circ = ~circ;
						w = -1;
					}
					cnt += w * int(std::upper_bound(pts[circ].begin(), pts[circ].end(), mi - d) - pts[circ].begin());
				}
				ans = std::max(ans, cnt);
			}
			for (int nxt : adj[cur]) {
				if (nxt == prv) continue;
				self(nxt, cur, mi);
			}
		}(0, -1, -1);
		std::cout << ans << '\n';
	}

	return 0;
}
