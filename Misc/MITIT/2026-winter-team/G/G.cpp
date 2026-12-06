#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	// 1 is +1, 0 is -1
	std::map<std::pair<std::string, std::string>, int> mem;
	auto solve_game = [&](this auto&& self, std::string cards, std::string leads) -> int {
		if (leads.empty()) return 0;
		auto key = std::make_pair(leads, cards);
		{
			auto it = mem.find(key);
			if (it != mem.end()) return it->second;
		}

		int N = int(leads.size());
		assert(int(cards.size()) == 2*N);
		char c = leads[0];
		std::string nleads = leads.substr(1);
		std::set<int> nvals;
		for (int i = 0; i < 2*N; i++) {
			if (cards[i] == c && cards[(i+1)%(2*N)] != c) {
				// try deleting this pair
				std::string ncards;
				if (i+1 == 2*N) {
					ncards = cards.substr(1, 2*N-2);
				} else {
					ncards = cards.substr(0, i) + cards.substr(i+2);
				}
				int nval = self(ncards, nleads);
				assert(c == '0' || c == '1');
				nval += ((c == '0') ^ (i + 1 == 2*N)) ? 1 : -1;
				nvals.insert(nval);
			}
		}
		if (nvals.size() != 1) {
			std::cerr << "bad " << cards << ' ' << leads << '\n';
			for (auto v : nvals) std::cerr << v << '\n';
			assert(false);
		}
		auto [it, did_insert] = mem.insert({key, *nvals.begin()});
		assert(did_insert);
		return it->second;
	};

	auto solve_fast = [&](std::string cards, std::string leads) -> int {
	};

	for (int N = 1; N <= 10; N++) {
		std::cerr << "testing " << N << '\n';
		std::string leads(N, '0');
		do {
			std::string cards = std::string(N, '0') + std::string(N, '1');
			do {
				solve_game(cards, leads);
				std::cerr << cards << ' ' << leads << ' ' << solve_game(cards, leads) << '\n';
			} while (std::next_permutation(cards.begin(), cards.end()));
		} while ([&]() -> bool {
			int i = N-1;
			while (true) {
				if (i < 0) return false;
				if (leads[i] == '1') {
					leads[i] = '0';
					i--;
				} else {
					leads[i] = '1';
					return true;
				}
			}
		}());
	}

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> cards(2*N, 0);
		for (int i = 0; i < N; i++) {
			int a; std::cin >> a;
			cards[a] = 1;
		}
		std::vector<int> leads(N);
		{
			std::string S; std::cin >> S;
			for (int i = 0; i < N; i++) {
				assert(S[i] == '0' || S[i] == '1');
				leads[i] = S[i] - '0';
			}
		}

		std::set<int> my_cards;
		std::set<int> their_cards;
		for (int i = 0; i < N; i++) {
		}
	}

	return 0;
}
