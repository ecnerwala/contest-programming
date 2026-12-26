#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M, K; std::cin >> N >> M >> K;
		std::array<int, 5> cnt; cnt.fill(0);
		for (int k = 0; k < K; k++) {
			int x, y, h; std::cin >> x >> y >> h;
			assert(h >= N + M - 2);
			if ((x == 1 || x == N) && (y == 1 || y == M)) {
				cnt[(x > 1) * 2 + (y > 1)]++;
			} else {
				cnt[4]++;
			}
		}
		if (cnt[4]) std::cout << -1 << '\n';
		else {
			std::vector<int> vals; vals.reserve(4);
			for (int a = 0; a < (N == 1 ? 1 : 2); a++) {
				for (int b = 0; b < (M == 1 ? 1 : 2); b++) {
					vals.push_back(cnt[a*2+b]);
				}
			}
			if (int(vals.size()) == 1) {
				std::cout << 0 << '\n';
			} else if (int(vals.size()) == 2) {
				std::cout << std::abs(vals[0] - vals[1]) << '\n';
			} else {
				std::cout << std::abs(vals[0] - vals[3]) + std::abs(vals[2] - vals[1]) << '\n';
			}
		}
	}

	return 0;
}
