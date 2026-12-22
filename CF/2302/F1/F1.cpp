#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<std::array<int, 2>> bounds(N);
		for (auto& [l, r] : bounds) std::cin >> l >> r;

		std::vector<int> A(N);
		std::iota(A.begin(), A.end(), 0);
		std::sort(A.begin(), A.end(), [&](int i, int j) -> bool {
			return bounds[i] < bounds[j];
		});
		std::vector<int> minimals; minimals.reserve(N);
		for (int i = 0; i < N; i++) {
			if (bounds[i])
		}
	}

	return 0;
}
