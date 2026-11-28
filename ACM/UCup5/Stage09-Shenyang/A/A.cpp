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
		int num_facs = 1;
		int num_prime_pows =0 ;
		for (auto& [p, e] : pfacs) {
			std::cin >> p >> e;
			num_facs *= (e+1);
		}

		std::vector<int64_t> facs(num_facs);
		std::vector<int64_t> prime_pows();
		{
			int cur_facs = 0;
			for (auto [p, e] : pfacs) {
				for (int i = 0; i < e; i++) {
				}
			}
		}
	}

	return 0;
}
