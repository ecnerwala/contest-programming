#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	auto solve = [&](this auto&& self, int N) -> std::vector<int> {
		assert(N >= 2);
		if (N == 2) {
			return {0, 3, 1, 2};
		}
		if (N & 1) {
			const auto ch = self(N-1);
			std::vector<int> ans(1 << N);
			ans[1] = 1 << (N-1);
			for (int l = 0; l < N-1; l++) {
				for (int i = 0; i < (1 << l); i++) {
					std::cerr << (1 << l) + i << ' ';
					int v = ch[(1 << l) + i];
					std::cerr << (1 << l) + i << ' ' << v << '\n';
					ans[(1 << (l+1)) + i] = v + (l&1) * ((1 << (N-1)) + 1);
					ans[(1 << (l+1)) + (1 << l) + i] = v + (!(l&1)) * ((1 << (N-1)) + 1);
				}
			}
			return ans;
		} else {
			const auto ch = self(N-2);
			std::vector<int> ans(1 << N);
			const int L = (1 << (N-2)) - 1;
			ans[1] = (1 << (N-1)) + 1;
			ans[2] = (1 << (N-1)) + 0;
			ans[3] = (1 << (N-1)) - 1;
			assert(ans[1] == 2 * L + 3);
			assert(ans[2] == 2 * L + 2);
			assert(ans[3] == 2 * L + 1);
			for (int l = 0; l < N-2; l++) {
				for (int i = 0; i < (1 << l); i++) {
					int v = ch[(1 << l) + i];
					assert(1 <= v && v <= L);
					int a = v; int b = v + 3 * L + 3;
					int c = (L + 1 - v) + L;
					assert(L + 1 <= c && c <= L + L);
					int d = (L + 1 - v) + 2 * L + 3;
					if (l & 1) {
						std::swap(a, b), std::swap(c, d);
					}
					ans[(4 << l) + i] = v + c;
					ans[(5 << l) + i] = v + d;
					ans[(6 << l) + i] = v + a;
					ans[(7 << l) + i] = v + b;
				}
			}
			return ans;
		}
	};
	for (int N = 2; N <= 20; N++) {
		std::vector<int> P = solve(N);
		std::vector<int> s = P;
		for (auto v : P) { std::cerr << v << ' '; } std::cerr << '\n';
		for (int i = 1; i < (1 << (N-1)); i++) {
			s[2*i] += s[i];
			s[2*i+1] += s[i];
		}
		int mi = *std::min_element(s.begin() + (1 << (N-1)), s.end());
		int ma = *std::max_element(s.begin() + (1 << (N-1)), s.end());
		std::cerr << ma << ' ' << mi << '\n';
		assert(ma - mi == 1);
	}

	for (int N = 2; N <= 4; N++) {
		std::vector<int> P(1 << N);
		std::iota(P.begin(), P.end(), 0);
		int best = 1 << N;
		do {
			std::vector<int> s = P;
			for (int i = 1; i < (1 << (N-1)); i++) {
				s[2*i] += s[i];
				s[2*i+1] += s[i];
			}
			int mi = *std::min_element(s.begin() + (1 << (N-1)), s.end());
			int ma = *std::max_element(s.begin() + (1 << (N-1)), s.end());
			if (ma - mi == 1) {
				for (int i = 1; i < (1 << N); i++) { std::cerr << P[i] << ' '; } std::cerr << '\n';
			}
			best = std::min(best, ma - mi);
		} while (std::next_permutation(P.begin() + 1, P.end()));
		std::cerr << best << '\n';
	}

	return 0;
}

// When N is odd, we can take 2 copies of height N-1, and add 2^(N-1) to every other row on the LHS / RHS.
