#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; int64_t S; int K; int64_t D; std::cin >> N >> S >> K >> D;
		struct pos_t {
			int64_t lo, hi;
		};
		std::vector<pos_t> pos(N);
		for (auto& [lo, hi] : pos) {
			int64_t x, s; std::cin >> x >> s;
			lo = x - s * D;
			hi = x + s * D;
		}
		std::sort(pos.begin(), pos.end(), [&](auto a, auto b) -> bool { return a.x < b.x; });
		{
			N = 0;
			for (int i = 0; i < int(pos.size()); i++) {
				if (N > 0 && pos[i].x == pos[N-1].x) {
					pos[N-1].s = std::max(pos[N-1].s, pos[i].s);
				} else {
					pos[N++] = pos[i];
				}
			}
			pos.resize(N);
		}
	}

	return 0;
}
