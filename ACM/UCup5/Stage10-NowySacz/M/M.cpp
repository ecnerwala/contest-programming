#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	using ld = long double;
	int N, M, E; std::cin >> N >> M >> E;
	ld P; std::cin >> P;

	auto pow_P = [&](this auto&& self, int l) -> ld {
		assert(l >= 0);
		if (l == 0) return 1;
		if (l == 1) return P;
		if (l & 1) return P * self(l-1);
		ld r = self(l/2);
		return r * r;
	};

	std::vector<std::tuple<int, int, int>> evts; evts.reserve(2*M+2);
	for (int f = 0; f < M; f++) {
		int a, b, s, t; std::cin >> a >> b >> s >> t; a--, b--;
		evts.push_back({2*s+1, a, f});
		evts.push_back({2*t+0, b, f});
	}
	std::sort(evts.begin(), evts.end());
	std::reverse(evts.begin(), evts.end());
	struct loc_t {
		int t;
		ld prob;
		ld tot_prob; // prob assuming you arrive at time t+1
	};
	std::vector<loc_t> locs(N, {E, 0, 0});
	locs[N-1] = {E, 1, 0};
	std::vector<ld> flight_prob(M, 0);
	for (auto [t, l, f] : evts) {
		bool is_start = t & 1;
		t >>= 1;
		if (t > E) continue;
		assert(t <= locs[l].t);
		if (is_start) {
			ld cur_prob = flight_prob[f];
			if (cur_prob > locs[l].prob) {
				// Now, we get some extra benefit for being early
				if (t < locs[l].t) {
					ld p_late = pow_P(locs[l].t - t);
					ld p_early = 1 - p_late;
					locs[l].tot_prob = p_early * locs[l].prob + p_late * locs[l].tot_prob;
				}
				locs[l].t = t;
				locs[l].prob = cur_prob;
			}
		} else {
			if (t > E) {
				flight_prob[f] = 0;
			} else {
				assert(t <= locs[l].t);
				ld p_late = pow_P(locs[l].t + 1 - t);
				ld p_early = 1 - p_late;
				flight_prob[f] = p_early * locs[l].prob + p_late * locs[l].tot_prob;
			}
			std::cerr << f << ' ' << flight_prob[f] << '\n';
		}
	}
	int l = 0;
	int t = 0;
	ld p_late = pow_P(locs[0].t + 1 - t);
	ld p_early = 1 - p_late;
	ld v = p_early * locs[l].prob + p_late * locs[l].tot_prob;
	std::cout << std::fixed << std::setprecision(20) << v << '\n';

	return 0;
}
