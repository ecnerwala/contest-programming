#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;

	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N);
		for (auto& a : A) std::cin >> a;

		auto res = [&]() -> std::optional<std::vector<int>> {
			for (int i = 0; i < N; i++) {
				if (A[i] == 0) return std::vector<int>({i});
			}
			std::vector<int> idx(N+1, -1);
			std::vector<int> sgn(N+1, 0);
			for (int i = 0; i < N; i++) {
				int v = std::abs(A[i]);
				int s = (A[i] > 0) - (A[i] < 0);
				if (idx[v] != -1) {
					assert(sgn[v] == -s);
					return std::vector<int>({idx[v], i});
				}
				idx[v] = i;
				sgn[v] = s;
			}

			// Now, we have +- k for all k from 1..N, is there a subset that equals 0?
			// If they're all the same sign, then no
			for (int i = N; i >= 1; i--) {
				assert(idx[i] != -1);
				sgn[i] *= sgn[1];
			}
			assert(sgn[1] == +1);
			for (int i = 2; i+1 <= N; i++) {
				if (sgn[i] == +1 && sgn[i+1] == -1) {
					return std::vector<int>({idx[1], idx[i], idx[i+1]});
				}
			}
			if (N <= 3) {
				return std::nullopt;
			}
			if (sgn[2] == +1) return std::nullopt;
			if (sgn[N] == -1) return std::nullopt;
			if (sgn[3] == +1) return std::nullopt; // -2 is the only negative
			int b = N;
			while (sgn[b-1] == +1) b--;
			return std::vector<int>({idx[1], idx[2], idx[b-1], idx[b]});
		}();

		if (res) {
			const auto& v = *res;
			assert(!v.empty());
			std::cout << v.size() << '\n';
			for (int i = 0; i < int(v.size()); i++) {
				std::cout << v[i]+1 << " \n"[i+1==int(v.size())];
			}
		} else {
			std::cout << -1 << '\n';
		}
	}

	return 0;
}
