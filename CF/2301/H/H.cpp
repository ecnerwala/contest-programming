#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; int64_t S; std::cin >> N >> S; S *= 2;
		struct fruit_t {
			int64_t pos, t;
		};
		std::vector<fruit_t> fruit(N);
		for (auto& [a, _] : fruit) {
			std::cin >> a;
			a *= 2;
		}
		for (auto& [_, t] : fruit) {
			std::cin >> t;
			t *= 2;
		}

		std::sort(fruit.begin(), fruit.end(), [&](auto a, auto b) -> bool { return a.t < b.t; });

		std::map<int64_t, int> incr, decr;
		auto dump_at = [&](int64_t t) -> void {
			for (auto [a, c] : incr) {
				std::cerr << "i " << a + t << ' ' << c << '\n';
			}
			for (auto [a, c] : decr) {
				std::cerr << "d " << a - t << ' ' << c << '\n';
			}
			std::cerr << '\n';
		};
		std::priority_queue<std::pair<int64_t, int64_t>, std::vector<std::pair<int64_t, int64_t>>, std::greater<std::pair<int64_t, int64_t>>> evts;
		for (auto [fpos, ft] : fruit) {
			while (!evts.empty() && evts.top().first <= ft) {
				auto [a, t] = evts.top(); evts.pop();
				std::cerr << "evt" << a << ' ' << t << '\n';
				dump_at(t);
				auto ait = incr.find(a - t);
				auto bit = decr.find(a + t);
				if (ait == incr.end() || bit == decr.end()) continue;
				if (ait->second > bit->second) {
					ait->second -= bit->second;
					ait = std::next(ait);
					bit = decr.erase(bit);
				} else if (ait->second < bit->second) {
					bit->second -= ait->second;
					ait = incr.erase(ait);
				} else {
					ait = incr.erase(ait);
					bit = decr.erase(bit);
				}
				if (ait != incr.begin() && bit != decr.end()) {
					ait = std::prev(ait);
					int64_t nt = (bit->first - ait->first) / 2;
					int64_t na = (bit->first + ait->first) / 2;
					assert(nt > t);
					evts.push({nt, na});
				}
				dump_at(t);
			}
			std::cerr << "apple at " << ft << '\n';
			dump_at(ft);
			{
				// insert a decr at fpos
				auto [bit, _] = decr.insert({fpos + ft, 0});
				bit->second++;
				auto ait = incr.upper_bound(fpos - ft);
				if (ait != incr.begin()) {
					ait = std::prev(ait);
					int64_t nt = (bit->first - ait->first) / 2;
					int64_t na = (bit->first + ait->first) / 2;
					assert(nt >= ft);
					evts.push({nt, na});
				}
			}
			{
				auto [ait, _] = incr.insert({fpos + S - ft, 0});
				ait->second++;
				auto bit = decr.lower_bound(fpos + S + ft);
				if (bit != decr.end()) {
					int64_t nt = (bit->first - ait->first) / 2;
					int64_t na = (bit->first + ait->first) / 2;
					assert(nt >= ft);
					evts.push({nt, na});
				}
			}
			dump_at(ft);
		}
		while (!evts.empty()) {
			auto [t, a] = evts.top(); evts.pop();
			std::cerr << "evt" << a << ' ' << t << '\n';
			dump_at(t);
			auto ait = incr.find(a - t);
			auto bit = decr.find(a + t);
			if (ait == incr.end() || bit == decr.end()) continue;
			if (ait->second > bit->second) {
				ait->second -= bit->second;
				ait = std::next(ait);
				bit = decr.erase(bit);
			} else if (ait->second < bit->second) {
				bit->second -= ait->second;
				ait = incr.erase(ait);
			} else {
				ait = incr.erase(ait);
				bit = decr.erase(bit);
			}
			if (ait != incr.begin() && bit != decr.end()) {
				ait = std::prev(ait);
				int64_t nt = (bit->first - ait->first) / 2;
				int64_t na = (bit->first + ait->first) / 2;
				assert(nt > t);
				evts.push({nt, na});
			}
			dump_at(t);
		}
		int ans = 0;
		for (auto [_, c] : incr) ans += c;
		std::cout << ans << '\n';
	}

	return 0;
}
