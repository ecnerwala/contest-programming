#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, K; std::cin >> N >> K;
		std::vector<int> V(N);
		for (int i = 0; i < N; i++) {
			int x, h; std::cin >> x >> h;
			V[i] = x + h;
		}
		std::cout << [&]() -> int {
			if (V[N-1] <= V[0]) return 0;
			if (V[N-1] - V[0] >= N) return -1;
			std::vector<int> dp(V[N-1] - V[0] + 1, K+1);
			dp[0] = 0;
			for (int i = 1; i+1 < N; i++) {
				if (V[0] < V[i] && V[i] <= V[N-1]) {
					int a = V[i] - V[0];
					// if we're at state a-1, then we have to pay 1
					dp[a] = std::min(dp[a], dp[a-1]);
					dp[a-1]++;
				}
			}
			for (int i = 0; i < V[N-1] - V[0]; i++) {
				if (dp[i] <= K)
			}
			return dp[V[N-1] - V[0]] <= K ? V[N-1] - V[0] : -1;
		}() << '\n';
	}

	return 0;
}
