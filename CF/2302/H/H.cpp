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

		std::vector<int64_t> vals;
		auto remove = [&](int64_t v) -> void {
		};
		auto insert = [&](int64_t v) -> void {
		};

		std::vector<int64_t> stk; stk.reserve(N);
		for (int i = N-1; i >= 0; i--) {
			int64_t cur = A[i];
			while (!stk.empty() && stk.back() >= cur) {
				if (stk.size() == 1) {
					stk.pop_back();
					continue;
				}
				remove(stk.back());
				cur -= stk.back(); stk.pop_back();
				remove(stk.back());
				cur += stk.back(); stk.pop_back();
				// cur should decrease
			}
			insert(cur);
			stk.push_back(cur);
		}
	}

	return 0;
}
