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
			return std::make_pair(bounds[i][0], -bounds[i][1]) < std::make_pair(bounds[j][0], -bounds[j][1]);
		});
		std::vector<int> minimals; minimals.reserve(N);
		for (int i : by_left) {
			while (!minimals.empty() && bounds[minimals.back()][1] >= bounds[i][1]) {
				bounds.pop_back();
			}
			bounds.push_back(i);
		}
	}

	return 0;
}
