#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, D; std::cin >> N >> D;
		std::vector<int> A(N); for (auto& a : A) std::cin >> a;
		// We want to see if any 2 have diff [D,2D)
		for (int i = 0, j = 0; i < N; i++) {
			while (j < N && A[j] < A[i] + D) j++;
			if (j < N && A[j] < A[i] + 2 * D)
		}
	}

	return 0;
}
