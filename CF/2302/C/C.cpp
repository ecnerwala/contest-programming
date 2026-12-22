#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> C(N); for (auto& c : C) std::cin >> c;

		// Consider the element N: rooting at N gives the max value.
		// Guy N is good always.
		// Everything else is good iff they're good in the max and not on the path from [r, N)
		int max_val = *std::max_element(C.begin(), C.end());
		for (int i = 0; i < N; i++) {
		}
	}

	return 0;
}
