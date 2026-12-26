#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		std::array<int, 7> A; A.fill(0);
		int ans = 0;
		for (int i = 1; i <= 6; i++) std::cin >> A[i];
		for (int c1 = 0; c1 <= 2 && c1 <= A[1]; c1++) {
			for (int c5 = 0; c5 <= 2 && c5 <= A[5]; c5++) {
				for (int c15 = 0; c15 <= 2 && c15 <= std::min({A[1] - c1, A[2], A[3], A[4], A[5]-c5}); c15++) {
					std::array<int, 7> S{
						0,
						A[1] - c1 - c15,
						A[2] - c15,
						A[3] - c15,
						A[4] - c15,
						A[5] - c15 - c5,
						A[6]
					};
					int num_groups = std::min({S[2], S[3], S[4], S[5], S[6]});
					for (int c126 = std::max(num_groups - 2, 0); c126 <= num_groups; c126++) {
						int cnd = c1 * 100 + c5 * 50 + c15 * 500;
						for (int i = 2; i <= 6; i++) {
							cnd += (S[i] - num_groups) / 3 * (i * 100);
						}
						int n1 = S[1];
						if (n1 <= c126) {
							cnd += n1 * 1500 + (c126 - n1) * 750;
						} else {
							int g1 = (n1 - c126) / 3;
							cnd += g1 * 1000 + c126 * 1500;
							if (3 * (g1 + 1) <= n1) {
								cnd += std::max(
									1000 + (c126 - (n1 - 3 * (g1 + 1))) * 750 + (n1 - 3 * (g1 + 1)) * 1500 - c126 * 1500
									(g1 + 1) * 1000 + std::min(c126, n1 - (3 * (g1 + 1))) * 1500
									- (g1 * 1000 + c126 * 1500)
									, 0);
							}
						}
						ans = std::max(ans, cnd);
					}
				}
			}
		}
		std::cout << ans << '\n';
	}

	return 0;
}
