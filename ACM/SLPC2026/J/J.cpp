#include <bits/stdc++.h>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		std::string S; std::cin >> S;
		int N = int(S.size());
		std::vector<int> pref(N+1);
		pref[0] = N;
		for (int i = 0; i < N; i++) pref[i+1] = pref[i] + (S[i] == 'S' ? +1 : -1);

		std::vector<int> last_idx(2*N+1, -1);
		std::vector<std::pair<int, int>> dp_exact(N+1, {-1, -1});
		std::vector<std::pair<int, int>> dp_any(N+1, {-1, -1});
		dp_any[0] = {0, 0};
		last_idx[pref[0]] = 0;
		for (int i = 1; i <= N; i++) {
			int j = std::exchange(last_idx[pref[i]], i);
			if (j != -1) {
				assert(dp_any[j].first != -1);
				{
					auto cnd = dp_any[j];
					cnd.first += i - j;
					cnd.second -= 1;
					dp_exact[i] = std::max(dp_exact[i], cnd);
				}
				if (dp_exact[j].first != -1) {
					auto cnd = dp_exact[j];
					cnd.first += i - j;
					cnd.second += 0;
					dp_exact[i] = std::max(dp_exact[i], cnd);
				}
			}
			dp_any[i] = dp_any[i-1];
			dp_any[i] = std::max(dp_any[i], dp_exact[i]);
		}
		std::cout << dp_any[N].first << ' ' << -dp_any[N].second << '\n';
	}

	return 0;
}
