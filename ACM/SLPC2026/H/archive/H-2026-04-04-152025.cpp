#pragma GCC optimize("unroll-loops")
#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,popcnt,abm,mmx") // Safe for yandex

#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,bmi,bmi2,mmx,avx,avx2,fma") // Requires AVX2
#include <bits/stdc++.h>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N, Q; std::cin >> N >> Q;
	std::string S; std::cin >> S;
	const int L = int(1e5) + 20;
	using bs = std::bitset<L>;
	bs cur;
	for (int i = 0; i < N; i++) {
		cur[i] = (S[i] == '1');
	}

	for (int q = 0; q < Q; q++) {
		int l, r; std::cin >> l >> r; l--;
		bs diffs = cur;
		diffs <<= (L - r);
		diffs >>= (L - (r-l));
		for (int z = 0; z < 17; z++) {
			diffs ^= diffs << (1 << z);
		}
		cur ^= diffs;
		diffs <<= (N+1 - (r-l));
		cur ^= diffs;
	}

	for (int i = 0; i < N; i++) {
		std::cout << cur[i];
	}
	std::cout << '\n';

	return 0;
}
