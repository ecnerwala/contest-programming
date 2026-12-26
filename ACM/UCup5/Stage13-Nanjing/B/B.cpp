#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, K, Q; std::cin >> N >> K >> Q;
		std::vector<int> A(N);
		for (auto& a : A) std::cin >> a;

		int min_hub = *std::max_element(A.begin(), A.end());
		for (int k = 0; k < K; k++) {
			int p; std::cin >> p; p--;
			min_hub = std::min(min_hub, A[p]);
		}
	}

	return 0;
}
