#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N, T; std::cin >> N >> T;
	int64_t tot = 0;
	for (int i = 0; i < N; i++) {
		int t; std::cin >> t;
		if (t > T) continue;
		int num_distract = T+1 - t;
		tot += num_distract;
	}
	std::cout << (tot <= 2 * T ? "TAK" : "NIE") << '\n';

	return 0;
}
