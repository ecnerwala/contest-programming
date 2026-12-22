#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, K; std::cin >> N >> K;
		std::string S; std::cin >> S;
		std::vector<int> pref_o(N+1);
		for (int i = 0; i < N; i++) {
			pref_o[i+1] = pref_o[i] + (S[i] == 'o');
		}
		std::vector<int> suff_l(N+1);
		for (int i = N-1; i >= 0; i--) {
			suff_l[i] = suff_l[i+1] + (S[i] == 'l');
		}

		int ans = 0;
		for (int i = 0; i+1 < N; i++) {
			int cost = (S[i] != 'w') + (suff_l[i+1] == 0);
			if (cost <= K) {
				ans = std::max(ans, std::min(i, pref_o[i] + (K - cost)) + 2);
			}
		}
		if (ans < 3) ans = 0;
		std::cout << ans << '\n';
	}

	return 0;
}
