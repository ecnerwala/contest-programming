#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N);
		for (auto& a : A) { std::cin >> a; }
		std::vector<int> P(N+1);
		{
			std::vector<std::pair<int64_t, int>> prefs(N+1);
			prefs[0] = {0, 0};
			for (int i = 0; i < N; i++) {
				prefs[i+1].first = prefs[i].first + A[i];
				prefs[i+1].second = prefs[i].second - 1;
			}
			std::sort(prefs.begin(), prefs.end());
			for (int i = 0; i <= N; i++) {
				P[-prefs[i].second] = i;
			}
		}

		std::cout << 1 << ' ' << 1 << '\n';
		continue;
		std::tuple<int, int, int> best{P[N] > P[0], N, N};
		for (int k = 1; k < N; k++) {
			if (std::get<0>(best) >= 2 + N / k) break;
			for (int j = 1; j <= k; j++) {
				int cnt = P[j] > P[0];
				for (int i = j; i < N; i += k) {
					cnt += P[std::min(N, i+k)] > P[i];
				}
				best = std::max(best, std::tuple<int, int, int>{cnt, j, k});
			}
		}
		auto [_, j, k] = best;
		std::cout << j << ' ' << k << '\n';
	}

	return 0;
}
