#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int K; std::cin >> K;
		struct pfac_t {
			int64_t p;
			int e;
		};
		std::vector<pfac_t> pfacs(K);
		int num_pows = 0;
		int num_facs = 1;
		for (auto& [p, e] : pfacs) {
			std::cin >> p >> e;
			assert(e > 0);
			num_pows += e;
			num_facs *= (e+1);
		}

		std::vector<int64_t> facs(num_facs);
		{
			facs[0] = 1;
			int cur_facs = 1;
			int idx = 1;
			for (auto [p, e] : pfacs) {
				for (int z = 0; z < cur_facs; z++) {
					int64_t a = facs[z];
					for (int i = 0; i < e; i++) {
						a *= p;
						facs[idx++] = a;
					}
				}
				assert(idx == cur_facs * (e+1));
				cur_facs = idx;
			}
		}
		std::sort(facs.begin(), facs.end());

		struct pow_t {
			int64_t p, q;
			int e;
		};
		std::vector<pow_t> pows(num_pows);
		{
			int idx = 0;
			for (auto [p, e] : pfacs) {
				int64_t v = 1;
				for (int z = 1; z <= e; z++) {
					v *= p;
					pows[idx++] = {p, v, z};
				}
			}
			assert(idx == num_pows);
		}
		std::sort(pows.begin(), pows.end(), [&](auto a, auto b) -> bool {
			return a.q < b.q;
		});

		// 1 is valid
		auto get_phi = [&](int64_t g) -> int64_t {
			//std::cerr << "good " << g << '\n';
			int64_t res = 1;
			for (auto [p, e] : pfacs) {
				while (g % p == 0) g /= p, e--;
				assert(e >= 0);
				if (!e) continue;
				e--;
				res *= p-1;
				for (; e > 0; e--) res *= p;
			}
			return res;
		};
		int64_t ans = get_phi(1);
		for (auto [p0, e0] : pfacs) {
			int i = 0;
			while (facs[i] != p0) i++;
			// now, all multiples of i
			auto it = pows.begin();
			
			int64_t cur_lcm = 1;
			int64_t cur_val = 1;
			int want_facs = 1;
			for (int j = i; j < num_facs; j += i) {
				cur_lcm = std::lcm(cur_lcm, facs[j]);

				while (it != pows.end() && it->q < facs[j]) ++it;
				if (it != pows.end() && facs[j] == it->q) {
					if (cur_val % (it->q / it->p) != 0) break;
					cur_val *= it->p;
					want_facs /= it->e;
					want_facs *= it->e + 1;
					//std::cerr << p0 << ' ' << cur_val << ' ' << want_facs << '\n';
				}
				if (j / i + 1 == want_facs && cur_val == cur_lcm) {
					ans += get_phi(cur_val);
				}
			}
		}
		std::cout << ans << '\n';
	}

	return 0;
}
