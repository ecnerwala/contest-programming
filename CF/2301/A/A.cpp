#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N);
		for (auto& a : A) std::cin >> a;
		int ans = 0;
		for (int i = 0; i < N; i++) {
			bool has = false;
			for (int j = 0; j < i; j++) {
				for (int k = 0; k <= j; k++) {
					if (A[j] + A[k] == A[i]) {
						has = true;
					}
				}
			}
			ans += has;
		}
		std::cout << ans << '\n';
	}

	return 0;
}
