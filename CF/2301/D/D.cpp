#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		assert(N >= 1 && M >= 1);
		std::vector<std::pair<int, int>> vals(N+M+1);
		vals[0] = {0, 0};
		for (int i = 0; i < N; i++) {
			int a; std::cin >> a;
			vals[1+i] = {a, 1};
		}
		for (int j = 0; j < M; j++) {
			int b; std::cin >> b;
			vals[1+N+j] = {-b, -1};
		}
		std::sort(vals.begin(), vals.end());

		// As want to come from the lowest N, Bs want to come from the highest M
		int64_t ans = -2e18;
		std::array<int, 3> perm{-1, 0, 1};
		do {
			int64_t cnd = 0;
			std::array<bool, 3> has_edge{false, false, false};
			for (int i = 0; i < 1+N+M; i++) {
				int tgt;
				if (i < N-1) {
					tgt = 1;
				} else if (i <= N+1) {
					tgt = perm[i-(N-1)];
				} else {
					tgt = -1;
				}
				if (tgt != vals[i].second) has_edge[tgt+1] = true;
				cnd += int64_t(vals[i].first) * (vals[i].second - tgt);
			}
			if (has_edge[0] && has_edge[1] && has_edge[2]) {
				ans = std::max(ans, cnd);
			}
		} while (std::next_permutation(perm.begin(), perm.end()));
		std::cout << ans << '\n';
	}

	return 0;
}
