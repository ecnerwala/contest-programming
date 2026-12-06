#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, L; int64_t D; std::cin >> N >> L >> D;
		std::vector<std::pair<int, int>> pts(N);
		for (int i = 0; i < N; i++) {
		}
		for (int i = 0; i < N; i++) {
			int p, v; std::cin >> p >> v;
			int64_t st = p;
			int64_t en = p + D * v;
		}
		// floor((st1 + st2) / L) .. floor((en1 + en2) / L)
	}

	return 0;
}
