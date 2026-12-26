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
				cnt[(x == N) * 2 + (y == M))];
			} else {
				cnt[4]++;
			}
		}
	}

	return 0;
}
