#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<std::array<int, 2>> bounds(N);
		for (auto& [l, r] : bounds) std::cin >> l >> r;

		std::vector<int> by_left(N);
		std::iota(by_left.begin(), by_left.end(), 0);
		std::sort(by_left.begin(), by_left.end(), [&](int i, int j) -> bool {
			return bounds[i] < bounds[j];
		});
		std::vector<int> minimals; minimals.reserve(N);
		for (int z = 0; z < N; z++) {
			if (i > 0 && bounds[i])
		}
	}

	return 0;
}
