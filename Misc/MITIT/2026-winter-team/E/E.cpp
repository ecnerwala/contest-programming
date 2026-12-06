#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, L; int64_t D; std::cin >> N >> L >> D;
		struct pt_t {
			int p, v;
		};
		std::vector<pt_t> pts(N);
		for (auto& [p, v] : pts) std::cin >> p >> v;
		std::sort(pts.begin(), pts.end(), [&](auto a, auto b) -> bool { return a.v < b.v; });

		// floor((st1 + st2) / L) .. floor((en1 + en2) / L)
		for (int i = 0; i < N; i++) {
			auto [p, v] = pts[i];
			int64_t st = p;
			int64_t en = p + D * v;
		}
	}

	return 0;
}
