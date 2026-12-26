#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, K, Q; std::cin >> N >> K >> Q;
		std::vector<int64_t> A(N);
		for (auto& a : A) std::cin >> a;

		assert(K > 0);
		int64_t min_hub = *std::max_element(A.begin(), A.end());
		for (int k = 0; k < K; k++) {
			int p; std::cin >> p; p--;
			min_hub = std::min(min_hub, A[p]);
		}
		std::cerr << "min_hub " << min_hub << '\n';

		std::vector<int64_t> cost(N);
		std::vector<int64_t> pref(N+1);
		pref[0] = 0;
		for (int i = 0; i < N; i++) {
			cost[i] = A[i] * A[(i+1)%N];
			pref[i+1] = pref[i] + cost[i];
		}

		std::vector<int64_t> hub(N);
		for (int i = 0; i < N; i++) {
			hub[i] = A[i] * min_hub;
		}
		for (int z = 0; z < 2; z++) {
			for (int i = 0; i < N; i++) {
				int j = (i+1)%N;
				hub[j] = std::min(hub[j], hub[i] + cost[i]);
			}
		}
		for (int z = 0; z < 2; z++) {
			for (int i = N-1; i >= 0; i--) {
				int j = (i+1)%N;
				hub[i] = std::min(hub[i], hub[j] + cost[i]);
			}
		}
		for (int i = 0; i < N; i++) {
			std::cerr << i << ' ' << A[i] << ' ' << hub[i] << '\n';
		}

		for (int q = 0; q < Q; q++) {
			int u, v; std::cin >> u >> v; u--, v--;
			assert(u != v);
			if (u > v) std::swap(u, v);
			assert(u < v);
			std::cerr << "query " << u << ' ' << v << '\n';
			std::cout << std::min({pref[v] - pref[u], pref[N] - pref[v] + pref[u], hub[u] + hub[v]}) << '\n';
		}
	}

	return 0;
}
