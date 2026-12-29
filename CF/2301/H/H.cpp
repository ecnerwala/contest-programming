#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, S; std::cin >> N >> S;
		struct fruit_t {
			int pos, t;
		};
		std::vector<fruit_t> fruit(N);
		for (auto& [a, _] : fruit) std::cin >> a;
		for (auto& [_, t] : fruit) std::cin >> t;

		// We always just move to somewhere with left edge or right edge == a fruit
	}

	return 0;
}
