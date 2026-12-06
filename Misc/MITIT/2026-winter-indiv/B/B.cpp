#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, M; std::cin >> N >> M;
		std::vector<std::string> G(N);
		for (auto& r : G) { std::cin >> r; assert(int(r.size()) == M); }

		// We do at most 1 op in each pair of adjacent rows
		std::cout << ([&]() -> bool {
			std::vector<int> prefs(N-1);
			{
				int tot = 0;
				for (int i = 0; i < N; i++) {
					for (auto v : G[i]) {
						assert(v == '0' || v == '1');
						tot ^= v - '0';
					}
					if (i == N-1) {
						if (tot) return false;
					} else {
						prefs[i] = tot;
					}
				}
				assert(!tot);
			}
			// take a run of odds
			for (int i = 0, j = 0; i < N-1; i = j) {
				if (prefs[i] == 0) {
					j = i+1;
					continue;
				}
				while (j < N-1 && prefs[j] == prefs[i]) j++;
				// rows i..j inclusive need some alternating thing
				std::vector<int> ok; ok.reserve(2); ok.push_back(-1);
				std::vector<int> nok; nok.reserve(2);
				for (int a = i; a < j; a++) {
					nok.clear();
					for (int b = 0; b < M; b++) {
						if (G[a][b] == '1' && G[a+1][b] == '1') {
							bool nonover = false;
							for (auto v : ok) if (v != b) { nonover = true; break; }
							if (nonover && nok.size() < 2) nok.push_back(b);
						}
					}
					std::swap(ok, nok);
					if (ok.empty()) return false;
				}
			}
			return true;
		}() ? "YES" : "NO") << '\n';
	}

	return 0;
}
