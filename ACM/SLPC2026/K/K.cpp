#include <bits/stdc++.h>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N, M; std::cin >> N >> M;
	std::vector<int> max_right(N+1, 0);
	for (int e = 0; e < M; e++) {
		int x, y; std::cin >> x >> y;
		max_right[x] = std::max(max_right[x], y-x);
	}
	for (int i = 0; i < N; i++) {
		max_right[i+1] = std::max(max_right[i+1], max_right[i] - 1);
	}

	int64_t ans = 0;

	int64_t val = 0;
	std::vector<std::pair<int, int>> stk; stk.reserve(N+2);
	stk.push_back({N+1, N+1});
	for (int i = N; i >= 0; i--) {
		std::cerr << i << ' ' << max_right[i] << '\n';
		assert(i == N || max_right[i] <= max_right[i+1] + 1);
		if (i < N && max_right[i] == max_right[i+1] + 1) {
			stk.pop_back();
			assert(stk.back().first >= max_right[i]);
			val += (stk.back().first == N+1 ? N+1 : (stk.back().second + max_right[i])) - i - 1;
		} else {
			assert(i == N || max_right[i] <= max_right[i+1]);
			val += max_right[i];
		}
		ans += val;
		std::cerr << val << '\n';
		assert(max_right[i] <= stk.back().first);
		while (stk.back().first == max_right[i]) stk.pop_back();
		stk.push_back({max_right[i], i});
	}
	using dbl = long double;
	std::cout << std::fixed << std::setprecision(20) << dbl(ans) / dbl(int64_t(int64_t(N) * int64_t(N+1) / 2)) << '\n';

	return 0;
}
