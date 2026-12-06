#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N);
		for (auto& a : A) { std::cin >> a; }
		std::vector<std::pair<int64_t, int>> prefs(N+1);
		{
			for (int i = 0; i < N; i++) {
				prefs[i+1].first = prefs[i].first + 1
			}
		}
		for (int i = 0; i < N; i++) pref[i+1] = pref[i] + A[i];
	}

	return 0;
}
