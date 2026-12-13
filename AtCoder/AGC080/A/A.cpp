#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(1 << N);
		for (auto& a : A) std::cin >> a;
		assert(!A[0]);

		for (int i = 0; i < N; i++) {
		}

	}

	return 0;
}
