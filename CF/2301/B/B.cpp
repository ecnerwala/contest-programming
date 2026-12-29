#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M, X, Y; std::cin >> N >> M >> X >> Y;
		if (X == 1 || X == N || Y == 1 || Y == M) {
			std::cout << "Alice" << '\n';
		} else {
			int cnt = (N&1) * (M&1) - 5;
			if (cnt & 1) {
				std::cout << "Alice" << '\n';
			} else {
				std::cout << "Bob" << '\n';
			}
		}
	}

	return 0;
}
