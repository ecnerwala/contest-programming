#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N); for (auto& a : A) std::cin >> a;
		std::vector<int> C(N-2); for (auto& c : C) std::cin >> c;
		std::vector<int> B(N-1);
		B[0] = 0;
		for (int i = 0; i < N-2; i++) {
			B[i+1] = B[i] + C[i];
		}
		// We just want to measure the variance
	}

	return 0;
}
