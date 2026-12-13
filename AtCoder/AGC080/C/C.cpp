#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	auto solve = [&](std::vector<int> P) -> std::optional<std::vector<std::array<int, 2>>> {
		int N = int(P.size());
		for (int i = 0; i < N; i++) {
			if (P[i] < i && P[i] > N-1-i) {
				return std::nullopt;
			}
		}
		std::vector<std::array<int, 2>> ops; ops.reserve(N * N);

		// First, we set up the suffix of P[i] == N-1-i
		// Then, we just move N-1 to the end through all mins, then N-2, then N-3, ...
		// Is getting the suffix to P[i] easier? or is it the same? Seems kinda same...
		// I think we want suffix == capped
		std::vector<int> invP(N, -1);
		for (int i = 0; i < N; i++) invP[P[i]] = i;
		auto swap_vals = [&](int v1, int v2) -> void {
			assert(v1 != v2);
			int i = invP[v1], j = invP[v2];
			ops.push_back({i, j});
			std::swap(P[i], P[j]);
			std::swap(invP[v1], invP[v2]);
		};

		// Our goal is to get [0,L) and [N-L,N) both in outwards order, one as the suffix and the other as a subsequence
		{
			int L = 1;
			while (2 * L < N) {
				assert(P[N-1] == 0 || P[N-1] == N-1);
				{
					bool hi = P[N-1] == N-1;
					if (P[N-L-1] == 0 || P[N-L-1] == N-1) {
						int v = hi ? N-1-L : L;
						for (int i = L-1; i >= 0; i--) {
							int ov = hi ? i : N-1-i;
							if (invP[v] < invP[ov]) {
								swap_vals(v, ov);
							}
						}
					} else {
						assert(P[N-L-1] == L || P[N-L-1] == N-L-1);
						if (std::abs(P[N-1] - P[N-L-1]) == L) {
							// Do nothing
						} else {
							// Swap the suffixes
							for (int i = L-1; i >= 0; i--) {
								swap_vals(i, N-1-i);
							}
						}
					}
					assert(P[N-L-1] == hi ? N-1-L : L);
				}
				if (2 * L + 1 == N) {
					L++;
					break;
				}
				{
					bool hi = P[N-1] == N-1;
					for (int i = L-1; i >= 0; i--) {
						swap_vals(hi ? N-i-2 : i+1, hi ? i : N-i-1);
					}
					for (int i = 0; i < L; i++) {
						int v = hi ? N-2-i : i+1;
						int ov = hi ? L : N-1-L;
						if (invP[v] < invP[ov]) {
							swap_vals(v, ov);
						}
					}
					for (int i = L-1; i >= 0; i--) {
						swap_vals(hi ? N-i-2 : i+1, hi ? i : N-i-1);
					}
				}
				L++;
			}
			assert(L == (N + 1) / 2);
		}
		if (P[N-1] != N-1) {
			int L = N/2;
			for (int i = L-1; i >= 0; i--) {
				swap_vals(i, N-1-i);
			}
		}
		assert(P[N-1] == N-1);
		{
			int L = N/2;
			for (int i = L/2 - 1; i >= 0; i--) {
				swap_vals(i, L-1-i);
			}
		}

		for (int i = 0; i < N; i++) assert(P[i] == i);

		return ops;
	};

	for (int N = 1; N <= 7; N++) {
		std::cerr << "testing " << N << '\n';
		std::map<std::vector<int>, int> dist;
		std::vector<std::vector<int>> q;
		{
			std::vector<int> P(N);
			std::iota(P.begin(), P.end(), 0);
			q.push_back(P);
			dist[P] = 0;
		}
		for (int z = 0; z < int(q.size()); z++) {
			std::vector<int> P = q[z];
			int d = dist[P];
			assert(d <= N * N);
			int mi = N;
			int ma = -1;
			for (int i = 0; i < N; i++) {
				int nmi = mi, nma = ma;
				for (int j = i+1; j < N; j++) {
					if ((P[j] < mi || P[j] > ma) && (P[i] < std::min(nmi, P[j]) || P[i] > std::max(nma, P[j]))) {
						std::vector<int> nP = P;
						std::swap(nP[i], nP[j]);
						auto [_, did_insert] = dist.insert({nP, d + 1});
						if (did_insert) {
							q.push_back(nP);
						}
					}

					nmi = std::min(nmi, P[j]);
					nma = std::max(nma, P[j]);
				}
				mi = std::min(mi, P[i]);
				ma = std::max(ma, P[i]);
			}
		}

		{
			std::vector<int> P(N);
			std::iota(P.begin(), P.end(), 0);
			do {
				bool is_good = true;
				for (int i = 0; i < N; i++) {
					is_good = is_good && (P[i] >= i || P[i] <= N-1-i);
				}
				assert(is_good == dist.count(P));
			} while (std::next_permutation(P.begin(), P.end()));
		}
	}

	for (int N = 1; N <= 10; N++) {
		std::cerr << "testing " << N << '\n';

		{
			std::vector<int> P(N);
			std::iota(P.begin(), P.end(), 0);
			do {
				auto res = solve(P);
				if (res) {
					assert(int(res->size()) <= N * N);
				}
			} while (std::next_permutation(P.begin(), P.end()));
		}
	}

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> P(N);
		for (auto& p : P) { std::cin >> p; p--; }
		auto res = solve(P);
		if (res) {
			std::cout << "Yes" << '\n';
			std::cout << res->size() << '\n';
			for (auto [i, j] : *res) {
				std::cout << i+1 << ' ' << j+1 << '\n';
			}
		} else {
			std::cout << "No" << '\n';
		}
	}

	return 0;
}
