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
		std::vector<int> buf(N);
		for (int b = 19; b >= 0; b--) {
			bool has_good = false;
			for (int i = 0, j = 0; i < N; i = j) {
				while (j < N && (A[j] & msk) == (A[i] & msk)) {
					j++;
				}
				int r = i;
				for (int z = 0; z < 2; z++) {
					int cnt = 0;
					for (int k = i; k < j; k++) {
						if (((A[k] >> b) & 1) == z) {
							buf[r++] = A[k];
							cnt++;
						}
					}
					if (cnt >= K) has_good = true;
				}
				assert(r == j);
			}
			if (has_good) {
				std::swap(A, buf);
				msk += (1 << b);
			} else {
				ans += (1 << b);
			}
		}
		std::cout << ans << '\n';
	}


	return 0;
}
