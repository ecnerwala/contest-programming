#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		// We kinda just want to bubble sort?
		std::vector<std::array<std::array<int, 2>, 2>> edges(M);
		for (auto& e : edges) {
			e.resize(M);
			for (auto& [x, y] : e) {
				std::cin >> x >> y; x--, y--;
			}
		}
	}

	return 0;
}
