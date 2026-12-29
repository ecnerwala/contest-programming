#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, K; std::cin >> N >> K;
		std::vector<int> A(N);
		for (auto& a : A) std::cin >> a;
		int msk = 0;
		int ans = 0;
		for (int b = 19; b >= 0; b--) {
			for (int i = 0, j = 0; i < N; i = j) {
				std::array<int, 2> cnt{0, 0};
				for (; j < N && (A[j] & msk) == (A[i] & msk); j++) {
					cnt += (A[j] >> b) & 1;
				}
			}
		}
	}


	return 0;
}
