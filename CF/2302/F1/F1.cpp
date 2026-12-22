#include <bits/stdc++.h>
#include <cassert>

template <typename T> using min_pq = std::priority_queue<T, std::vector<T>, std::greater<T>>;

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<std::array<int, 2>> bounds(N);
		for (auto& [l, r] : bounds) std::cin >> l >> r;

		std::vector<int> by_left(N);
		std::iota(by_left.begin(), by_left.end(), 0);
		std::sort(by_left.begin(), by_left.end(), [&](int i, int j) -> bool {
			return std::make_pair(bounds[i][0], -bounds[i][1]) < std::make_pair(bounds[j][0], -bounds[j][1]);
		});
		std::vector<int> mins; mins.reserve(N);
		for (int i : by_left) {
			while (!mins.empty() && bounds[mins.back()][1] >= bounds[i][1]) {
				mins.pop_back();
			}
			mins.push_back(i);
		}
		std::vector<bool> is_min(N);
		for (auto v : mins) is_min[v] = true;

		std::vector<int> locs; locs.reserve(N);
		std::vector<int> ans(N, -1);

		auto it = by_left.begin();
		min_pq<std::pair<int, int>> non_mins;
		bool good = true;
		for (int l = 0, r = 0; l < int(mins.size()); l = r) {
			r = l+1;
			while (r < int(mins.size()) && bounds[mins[r]][0] <= bounds[mins[r-1]][1]) r++;

			[&]() -> void {
				if (!((r - l) & 1)) {
					for (int i = l; i < r; i += 2) {
						int x = bounds[mins[i]][1];
						assert(bounds[mins[i+1]][0] <= x);
						locs.push_back(x);
						ans[mins[i]] = x;
						ans[mins[i+1]] = x;
					}
					return;
				}
				for (int i = l; i+2 < r; i += 2) {
					if (bounds[mins[i+2]][0] <= bounds[mins[i]][1]) {
						// link them
						for (int j = l; j < i; j += 2) {
							int x = bounds[mins[j]][1];
							locs.push_back(x);
							ans[mins[j]] = x;
							ans[mins[j+1]] = x;
						}
						{
							int x = bounds[mins[i]][1];
							locs.push_back(x);
							ans[mins[i]] = x;
							ans[mins[i+1]] = x;
							ans[mins[i+2]] = x;
						}
						for (int j = i+3; j < r; j += 2) {
							int x = bounds[mins[j]][1];
							locs.push_back(x);
							ans[mins[j]] = x;
							ans[mins[j+1]] = x;
						}
						return;
					}
				}

				for (; it != by_left.end() && bounds[*it][0] <= bounds[mins[r-1]][1]; ++it) {
					int v = *it;
					if (is_min[v]) continue;
					non_mins.push({bounds[v][1], v});
				}
				while (!non_mins.empty() && non_mins.top().first < bounds[mins[l]][0]) non_mins.pop();

				if (non_mins.empty()) {
					good = false;
					return;
				}

				{
					int k = non_mins.top().second; non_mins.pop();
					assert(bounds[k][1] >= bounds[mins[l]][0]);
					for (int i = l; true; i += 1) {
						assert(i < r);
						if (std::max(bounds[mins[i]][0], bounds[k][0]) <= std::min(bounds[mins[i]][1], bounds[k][1])) {
							for (int j = l; j < i; j += 2) {
								int x = bounds[mins[j]][1];
								locs.push_back(x);
								ans[mins[j]] = x;
								ans[mins[j+1]] = x;
							}
							{
								int x = std::min(bounds[mins[i]][1], bounds[k][1]);
								locs.push_back(x);
								ans[mins[i]] = x;
								ans[k] = x;
							}
							for (int j = i+1; j < r; j += 2) {
								int x = bounds[mins[j]][1];
								locs.push_back(x);
								ans[mins[j]] = x;
								ans[mins[j+1]] = x;
							}
							return;
						}
					}
				}
				assert(false);
			}();

			if (!good) break;
		}

		if (good) {
			for (int i = 0; i < N; i++) {
				if (ans[i] == -1) {
					ans[i] = *std::lower_bound(locs.begin(), locs.end(), bounds[i][0]);
				}
				assert(bounds[i][0] <= ans[i] && ans[i] <= bounds[i][1]);
			}
			std::cout << "YES" << '\n';
			for (int i = 0; i < N; i++) {
				std::cout << ans[i] << " \n"[i+1==N];
			}
		} else {
			std::cout << "NO" << '\n';
		}
	}

	return 0;
}
