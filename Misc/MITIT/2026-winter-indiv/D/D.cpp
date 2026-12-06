#include <bits/stdc++.h>
#include <cassert>

template <typename T> using min_pq = std::priority_queue<T, std::vector<T>, std::greater<T>>;
int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		std::cerr << "case " << N << ' ' << M << '\n';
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
		min_pq<std::pair<ld, int>> pq;
		auto update_cnds = [&](int i) -> void {
			assert(cnt_has[i]);
			ld cnd = (tot_has[i] + int(adj[i].size())) / cnt_has[i];
			std::cerr << "update_cnds " << i << ' ' << cnd << '\n';
			if (cnd < d_bot[i]) {
				pq.push({d_bot[i] = cnd, i});
			}
		};
		auto set_d = [&](int i, ld v) -> void {
			if (d_top[i]) return;
			std::cerr << "set_d " << i << ' ' << v << '\n';
			d_top[i] = v;
			for (int j : adj[i]) {
				cnt_has[j]++;
				tot_has[j] += v;
				update_cnds(j);
			}
		};
		set_d(N-1, 0);
		d_bot[N-1] = 0;
		pq.push({0, N-1});
		while (!pq.empty()) {
			auto [v, i] = pq.top(); pq.pop();
			if (vis[i]) continue;
			vis[i] = true;
			set_d(i, v);
			for (int j : adj[i]) {
				set_d(j, v);
			}
		}
		std::cout << std::fixed << std::setprecision(20) << *d_top[0] << '\n';
	}

	return 0;
}
