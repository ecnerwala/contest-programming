#include <bits/stdc++.h>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N, Q; std::cin >> N >> Q;
	std::string S; std::cin >> S;
	const int L = int(1e2) + 20;
	using bs = std::bitset<L>;
	bs cur;
	for (int i = 0; i < N; i++) {
		cur[i+1] = cur[i] ^ (S[i] == '1');
	}

	for (int q = 0; q < Q; q++) {
		int l, r; std::cin >> l >> r; l--;
		bs diffs = cur ^ (cur >> 1);
		std::cerr << diffs << '\n';
		diffs <<= (L - r);
		diffs >>= (L - (r-l));
		std::cerr << l << ' ' << r << '\n';
		std::cerr << diffs << '\n';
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
