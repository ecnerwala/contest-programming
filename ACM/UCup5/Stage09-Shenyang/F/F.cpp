#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; int64_t D; std::cin >> N >> D;
		std::vector<int> A(N); for (auto& a : A) std::cin >> a;
		std::cout << [&]() -> int {
			// We want to see if any 2 have diff [D,2D)
			{
				bool has_1 = false;
				for (int i = 0, j = 0; i < N; i++) {
					while (j < N && A[j] < A[i] + D) j++;
					if (j < N && A[j] < int64_t(A[i]) + 2 * D) {
						has_1 = true;
						break;
					}
				}
				if (!has_1) return 1;
			}
			{
				bool has_2 = false;
				for (int i = 0, j = 0; i < N; i++) {
					while (j < N && A[j] < A[i] + 2 * D) j++;
					if (j < N && A[j] < int64_t(A[i]) + 3 * D) {
						has_2 = true;
						break;
					}
				}
				if (!has_2) return 2;
			}

			// Now, we either need do
			{
				std::vector<int> par(2*N, -1);
				auto get_par = [&](int a) -> int {
					while (par[a] >= 0) {
						if (par[par[a]] >= 0) par[a] = par[par[a]];
						a = par[a];
					}
					return a;
				};
				auto merge = [&](int a, int b) -> bool {
					a = get_par(a);
					b = get_par(b);
					if (a == b) return false;
					if (par[a] > par[b]) std::swap(a, b);
					par[a] += par[b];
					par[b] = a;
					return true;
				};
				std::vector<int> pref_eq(N);
				for (int i = 0, j = 0, k = 0; i < N; i++) {
					while (j < N && A[j] < A[i] + D) j++;
					while (k < N && A[k] < A[i] + 2 * D) k++;
					if (j < k) {
						pref_eq[j]++;
						pref_eq[k-1]--;
						merge(2*i+0, 2*j+1);
						merge(2*i+1, 2*j+0);
					}
				}
				for (int i = 0; i+1 < N; i++) {
					if (pref_eq[i]) {
						merge(2*i+0, 2*i+2);
						merge(2*i+1, 2*i+3);
					}
					pref_eq[i+1] += pref_eq[i];
				}
				bool can_split = true;
				for (int i = 0; i < N; i++) {
					if (get_par(2*i) == get_par(2*i+1)) { can_split = false; break; }
				}
				return can_split ? 2 : 3;
			}
		}() << '\n';
	}

	return 0;
}
