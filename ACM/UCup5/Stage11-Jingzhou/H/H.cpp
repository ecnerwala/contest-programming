#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int K; std::cin >> K;
		using i128 = __int128_t;
		std::vector<int> L(K);
		int TOT_L = 0;
		for (auto& l : L) {
			std::cin >> l;
			TOT_L += l;
		}
		struct evt_t {
			i128 p;
			bool st;
			int a;
		};
		std::vector<evt_t> evts;
		evts.reserve(2 * TOT_L);
		for (int k = 0; k < K; k++) {
			i128 pos = 0;
			for (int i = 0; i < L[k]; i++) {
				int64_t v; std::cin >> v;
				int a = __builtin_ctzll(v);
				evts.push_back({pos, true, a});
				pos += v;
				evts.push_back({pos, false, a});
			}
		}
		assert(int(evts.size()) == 2 * TOT_L);
		std::sort(evts.begin(), evts.end(), [&](auto a, auto b) -> bool {
			return a.p < b.p;
		});
		std::vector<evt_t> buf(2 * TOT_L);
		i128 ans = 0;
		auto to_string = [](i128 a) -> std::string {
			assert(a >= 0);
			std::string res;
			while (a) {
				res += char('0' + (a % 10));
				a /= 10;
			}
			if (res.empty()) res += '0';
			std::reverse(res.begin(), res.end());
			return res;
		};
		[&](this auto&& self, int cur_a, int lo, int hi) -> void {
			assert(lo <= hi);
			if (lo == hi) return;
			{
				// First, evaluate the current range
				int cnt = 0;
				i128 pos = 0;
				for (int k = lo; k < hi; k++) {
					assert(evts[k].p >= pos);
					ans += std::min(cnt, K - cnt) * (evts[k].p - pos);
					pos = evts[k].p;
					cnt += evts[k].st ? 1 : -1;
				}
				assert(cnt == 0);
			}
			{
				// Now, split them
				int nhi = lo, nlo = hi;
				for (int k = lo; k < hi; k++) {
					if (evts[k].a <= cur_a) continue;
					bool dir = evts[k].p & 1;
					evts[k].p >>= 1;
					if (dir) {
						// go right
						buf[--nlo] = evts[k];
					} else {
						buf[nhi++] = evts[k];
					}
				}
				for (int k = lo; k < nhi; k++) evts[k] = buf[k];
				for (int k = nlo; k < hi; k++) evts[k] = buf[hi + nlo - 1 - k];
				self(cur_a + 1, lo, nhi);
				self(cur_a + 1, nlo, hi);
			}
		}(0, 0, int(evts.size()));
		std::cout << to_string(ans) << '\n';
	}

	return 0;
}
