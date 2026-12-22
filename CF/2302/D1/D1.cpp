#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N); for (auto& a : A) std::cin >> a;
		std::vector<int> B(N-2); for (auto& b : B) std::cin >> b;
		auto res = [&]() -> std::optional<int> {
			int64_t max_a = *std::max_element(A.begin(), A.end());
			for (auto b : B) {
				if (b > 2 * max_a || b < -2 * max_a) return std::nullopt;
			}
			std::vector<int64_t> C(N-1);
			C[0] = 0;
			for (int i = 0; i < N-2; i++) {
				C[i+1] = C[i] + B[i];
			}
			for (auto c : C) {
				if (c > 2 * max_a || c < -2 * max_a) return std::nullopt;
			}
			std::vector<int64_t> D(N);
			D[0] = 0;
			for (int i = 0; i < N-1; i++) {
				D[i+1] = D[i] + C[i];
			}
			// x = A[0], y = A[1]-A[0]; abs(D[i]) <= 2 * max_a * i
			// We want {D[i] + x + y * i} = {A}
			// Compute the variance: Var[S] = sum(s_i^2) / N - (sum(s_i))^2 / N^2 ~ N * sum(s_i^2) - sum(s_i)^2
			// Var[D] = N * sum((D[i] + x + y * i)^2) - sum(D[i] + x + y * i)^2
			// Var[D] = N * sum((D[i] + y * i)^2) - sum(D[i] + y * i)^2
			using i128 = __int128_t;
			// val[0] + 2 val[1] y + val[2] y^2 = 0
			// TODO: val[0] may overflow??
			std::array<i128, 3> val{0, 0, 0};
			i128 tot_D = 0;
			i128 tot_i = 0;
			for (int i = 0; i < N; i++) {
				val[0] += i128(D[i]) * i128(D[i]);
				val[1] += i128(i) * i128(D[i]);
				val[2] += i128(i) * i128(i);
				tot_D += D[i];
				tot_i += i;
			}
			val[0] *= N;
			val[1] *= N;
			val[2] *= N;
			val[0] -= tot_D * tot_D;
			val[1] -= tot_D * tot_i;
			val[2] -= tot_i * tot_i;

			i128 tot_A = 0;
			i128 tot_A2 = 0;
			for (int i = 0; i < N; i++) {
				tot_A += A[i];
				tot_A2 += i128(A[i]) * i128(A[i]);
			}
			val[0] -= tot_A2 * N - tot_A;

			// Now, solve this quadratic: (sqrt(b^2 - ac) - b) / a
		}();
		if (res) {
			for (int i = 0; i < N; i++) {
				std::cout << (*res)[i] << " \n"[i+1==N];
			}
		} else {
			std::cout << -1 << '\n';
		}
	}

	return 0;
}
