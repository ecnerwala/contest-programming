#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N);
		for (auto& a : A) std::cin >> a;

		std::vector<int64_t> pref(N+1);
		for (int i = 0; i < N; i++) { pref[i+1] = pref[i] + A[i]; }

		std::vector<std::pair<int64_t, int>> vals(N);
		std::vector<std::pair<int, int>> removes;

		std::vector<std::pair<int64_t, int>> stk; stk.reserve(N);
		for (int i = N-1; i >= 0; i--) {
			int64_t cur = A[i];
			while (!stk.empty() && stk.back().first >= cur) {
				if (stk.size() == 1) {
					stk.pop_back();
					continue;
				}
				removes.push_back({stk.back().second, i});
				cur -= stk.back().first; stk.pop_back();
				removes.push_back({stk.back().second, i});
				cur += stk.back().first; stk.pop_back();
				// cur should decrease
			}
			stk.push_back(vals[i] = {cur, i});
		}

		std::sort(vals.begin(), vals.end());
		std::vector<int> idx(N);
	}

	return 0;
}
