#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> C(N); for (auto& c : C) std::cin >> c;
		std::vector<std::vector<int>> adj(N);
		for (int e = 0; e < N-1; e++) {
			int u, v; std::cin >> u >> v; u--, v--;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}

		// Consider the element N: rooting at N gives the max value.
		// Guy N is good always.
		// Everything else is good iff they're good in the max and not on the path from [r, N)
		int max_val = *std::max_element(C.begin(), C.end());
		int rt = [&]() -> int {
			for (int i = 0; i < N; i++) {
				if (C[i] == max_val && adj[i].size() == 1) return i;
			}
			for (int i = 0; i < N; i++) {
				if (C[i] == max_val) return i;
			}
			assert(false);
		}();
		int hi = N;
		int lo = 0;
		std::vector<int> A(N);
		bool good = true;
		int tot_cnt = 0;
		[&](this auto&& self, int cur, int prv, int prv_val) -> void {
			if (C[cur] == prv_val) {
				assert(prv != -1);
				if (int(adj[cur].size()) == 1) {
					good = false;
				}
				A[cur] = ++lo;
			} else if (C[cur] + 1 == prv_val) {
				tot_cnt++;
				A[cur] = hi--;
			} else {
				good = false;
			}
			for (int nxt : adj[cur]) {
				if (nxt == prv) continue;
				self(nxt, cur, C[cur]);
			}
		}(rt, -1, max_val+1);
		if (tot_cnt != max_val) good = false;
		if (good) {
			for (int i = 0; i < N; i++) std::cout << A[i] << " \n"[i+1==N];
		} else {
			std::cout << -1 << '\n';
		}
	}

	return 0;
}
