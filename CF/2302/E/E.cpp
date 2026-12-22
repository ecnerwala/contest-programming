#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		// We kinda just want to bubble sort?
		std::vector<std::array<std::array<int, 2>, 2>> edges(M);
		for (int z = 0; z < 2; z++) {
			for (auto& e : edges) {
				auto& [x, y] = e[z];
				std::cin >> x >> y; x--, y--;
			}
		}
		for (int i = 0; i < N; i++) {
		}
	}

	return 0;
}
