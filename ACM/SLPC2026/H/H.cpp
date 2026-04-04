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
		for (int i = 0; i < N; i++) { std::cerr << (cur[i+1] ^ cur[i]); } std::cerr << '\n';
	}

	for (int i = 0; i < N; i++) {
		std::cout << (cur[i+1] ^ cur[i]);
	}
	std::cout << '\n';

	return 0;
}
