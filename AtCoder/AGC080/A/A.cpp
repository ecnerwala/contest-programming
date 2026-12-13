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

		int64_t ans = 0;
		std::vector<int64_t> S(1 << N);
		std::vector<int64_t> V(N);
		for (int i = N-1; i >= 0; i--) {
			int64_t v = 0;
			for (int a = (1 << i); a < (1 << N); a += (2 << i)) {
				v = std::max(v, A[a] - S[a - (1 << i)]);
			}
			for (int a = (1 << i); a < (1 << N); a += (2 << i)) {
				S[a] = S[a - (1 << i)] + v;
			}
			V[i] = v;
			ans += v << i;
		}
	}

	return 0;
}
