#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		std::vector<std::string> G(N);
		for (auto& r : G) { std::cin >> r; assert(int(r.size()) == M); }

		// We do at most 1 op in each pair of adjacent rows
		std::cout << ([&]() -> bool {
			std::vector<int> prefs(N-1);
			{
				int tot = 0;
				for (int i = 0; i < N; i++) {
					for (auto v : G[i]) {
						assert(v == '0' || v == '1');
						tot ^= v - '0';
					}
					if (i == N-1) {
						if (tot) return false;
					}
					prefs[i] = tot;
				}
				if (tot) {
					return false;
				}
			}
		}() ? "YES" : "NO") << '\n';
	}

	return 0;
}
