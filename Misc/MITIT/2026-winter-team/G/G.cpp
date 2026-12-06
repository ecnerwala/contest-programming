#include <bits/stdc++.h>
#include <cassert>

#if 1 // region https://github.com/ecnerwala/cp-book (`scripts/bundle.py ds/seg_tree.hpp`)
#include <cassert>
#include <array>
#include <ostream>
#line 2 "/home/andrew/dev/cp-book/src/ds/seg_tree.hpp"

#line 6 "/home/andrew/dev/cp-book/src/ds/seg_tree.hpp"

namespace wala::seg_tree {

// Floor of log_2(a); index of highest 1-bit
inline int floor_log_2(int a) {
	return a ? (8 * sizeof(a)) - 1 - __builtin_clz(a) : -1;
}

inline int ceil_log_2(int a) {
	return a ? floor_log_2(2*a-1) : -1;
}

inline int next_pow_2(int a) {
	return 1 << ceil_log_2(a);
}

struct point {
	int a;
	point() : a(0) {}
	explicit point(int a_) : a(a_) { assert(a >= -1); }

	explicit operator bool () { return bool(a); }

	// This is useful so you can directly do array indices
	/* implicit */ operator int() const { return a; }

	point c(bool z) const {
		return point((a<<1)|z);
	}

	point operator [] (bool z) const {
		return c(z);
	}

	point p() const {
		return point(a>>1);
	}

	friend std::ostream& operator << (std::ostream& o, const point& p) { return o << int(p); }

	template <typename F> void for_each(F f) const {
		for (int v = a; v > 0; v >>= 1) {
			f(point(v));
		}
	}

	template <typename F> void for_each_down(F f) const {
		// strictly greater than 0
		for (int L = floor_log_2(a); L >= 0; L--) {
			f(point(a >> L));
		}
	}

	template <typename F> void for_each_up(F f) const {
		for (int v = a; v > 0; v >>= 1) {
			f(point(v));
		}
	}

	template <typename F> void for_parents_down(F f) const {
		// strictly greater than 0
		for (int L = floor_log_2(a); L > 0; L--) {
			f(point(a >> L));
		}
	}

	template <typename F> void for_parents_up(F f) const {
		for (int v = a >> 1; v > 0; v >>= 1) {
			f(point(v));
		}
	}

	point& operator ++ () { ++a; return *this; }
	point operator ++ (int) { return point(a++); }
	point& operator -- () { --a; return *this; }
	point operator -- (int) { return point(a--); }
};

struct range {
	int a, b;
	range() : a(1), b(1) {}
	range(int a_, int b_) : a(a_), b(b_) {
		assert(1 <= a && a <= b && b <= 2 * a);
	}
	explicit range(std::array<int, 2> r) : range(r[0], r[1]) {}

	explicit operator std::array<int, 2>() const {
		return {a,b};
	}

	const int& operator[] (bool z) const {
		return z ? b : a;
	}

	friend std::ostream& operator << (std::ostream& o, const range& r) { return o << "[" << r.a << ".." << r.b << ")"; }

	// Iterate over the range from outside-in.
	//   Calls f(point a)
	template <typename F> void for_each(F f) const {
		for (int x = a, y = b; x < y; x >>= 1, y >>= 1) {
			if (x & 1) f(point(x++));
			if (y & 1) f(point(--y));
		}
	}

	// Iterate over the range from outside-in.
	//   Calls f(point a, bool is_right)
	template <typename F> void for_each_with_side(F f) const {
		for (int x = a, y = b; x < y; x >>= 1, y >>= 1) {
			if (x & 1) f(point(x++), false);
			if (y & 1) f(point(--y), true);
		}
	}

	// Iterate over the range from left to right.
	//    Calls f(point)
	template <typename F> void for_each_l_to_r(F f) const {
		int anc_depth = floor_log_2((a-1) ^ b);
		int anc_msk = (1 << anc_depth) - 1;
		for (int v = (-a) & anc_msk; v; v &= v-1) {
			int i = __builtin_ctz(v);
			f(point(((a-1) >> i) + 1));
		}
		for (int v = b & anc_msk; v; ) {
			int i = floor_log_2(v);
			f(point((b >> i) - 1));
			v ^= (1 << i);
		}
	}

	// Iterate over the range from right to left.
	//    Calls f(point)
	template <typename F> void for_each_r_to_l(F f) const {
		int anc_depth = floor_log_2((a-1) ^ b);
		int anc_msk = (1 << anc_depth) - 1;
		for (int v = b & anc_msk; v; v &= v-1) {
			int i = __builtin_ctz(v);
			f(point((b >> i) - 1));
		}
		for (int v = (-a) & anc_msk; v; ) {
			int i = floor_log_2(v);
			f(point(((a-1) >> i) + 1));
			v ^= (1 << i);
		}
	}

	template <typename F> void for_parents_down(F f) const {
		int x = a, y = b;
		if ((x ^ y) > x) { x <<= 1, std::swap(x, y); }
		int dx = __builtin_ctz(x);
		int dy = __builtin_ctz(y);
		int anc_depth = floor_log_2((x-1) ^ y);
		for (int i = floor_log_2(x); i > dx; i--) {
			f(point(x >> i));
		}
		for (int i = anc_depth; i > dy; i--) {
			f(point(y >> i));
		}
	}

	template <typename F> void for_parents_up(F f) const {
		int x = a, y = b;
		if ((x ^ y) > x) { x <<= 1, std::swap(x, y); }
		int dx = __builtin_ctz(x);
		int dy = __builtin_ctz(y);
		int anc_depth = floor_log_2((x-1) ^ y);
		for (int i = dx+1; i <= anc_depth; i++) {
			f(point(x >> i));
		}
		for (int v = y >> (dy+1); v; v >>= 1) {
			f(point(v));
		}
	}
};

struct in_order_layout {
	// Alias them in for convenience
	using point = seg_tree::point;
	using range = seg_tree::range;

	int N, S;
	in_order_layout() : N(0), S(0) {}
	in_order_layout(int N_) : N(N_), S(N ? next_pow_2(N) : 0) {}

	point get_point(int a) const {
		assert(0 <= a && a < N);
		a += S;
		return point(a >= 2 * N ? a - N : a);
	}

	range get_range(int a, int b) const {
		assert(0 <= a && a <= b && b <= N);
		if (N == 0) return range();
		a += S, b += S;
		return range((a >= 2 * N ? 2*(a-N) : a), (b >= 2 * N ? 2*(b-N) : b));
	}

	range get_range(std::array<int, 2> p) const {
		return get_range(p[0], p[1]);
	}

	int get_leaf_index(point pt) const {
		int a = int(pt);
		assert(N <= a && a < 2 * N);
		return (a < S ? a + N : a) - S;
	}

	std::array<int, 2> get_node_bounds(point pt) const {
		int a = int(pt);
		assert(1 <= a && a < 2 * N);
		int l = __builtin_clz(a) - __builtin_clz(2*N-1);
		int x = a << l, y = (a+1) << l;
		assert(S <= x && x < y && y <= 2*S);
		return {(x >= 2 * N ? (x>>1) + N : x) - S, (y >= 2 * N ? (y>>1) + N : y) - S};
	}

	int get_node_split(point pt) const {
		int a = int(pt);
		assert(1 <= a && a < N);
		int l = __builtin_clz(2*a+1) - __builtin_clz(2*N-1);
		int x = (2*a+1) << l;
		assert(S <= x && x < 2*S);
		return (x >= 2 * N ? (x>>1) + N : x) - S;
	}

	int get_node_size(point pt) const {
		auto bounds = get_node_bounds(pt);
		return bounds[1] - bounds[0];
	}
};

struct circular_layout {
	// Alias them in for convenience
	using point = seg_tree::point;
	using range = seg_tree::range;

	int N;
	circular_layout() : N(0) {}
	circular_layout(int N_) : N(N_) {}

	point get_point(int a) const {
		assert(0 <= a && a < N);
		return point(N + a);
	}

	range get_range(int a, int b) const {
		assert(0 <= a && a <= b && b <= N);
		if (N == 0) return range();
		return range(N + a, N + b);
	}

	range get_range(std::array<int, 2> p) const {
		return get_range(p[0], p[1]);
	}

	int get_leaf_index(point pt) const {
		int a = int(pt);
		assert(N <= a && a < 2 * N);
		return a - N;
	}

	// Returns {x,y} so that 0 <= x < N and 1 <= y <= N
	// If the point is non-wrapping, then 0 <= x < y <= N
	std::array<int, 2> get_node_bounds(point pt) const {
		int a = int(pt);
		assert(1 <= a && a < 2 * N);
		int l = __builtin_clz(a) - __builtin_clz(2*N-1);
		int S = next_pow_2(N);
		int x = a << l, y = (a+1) << l;
		assert(S <= x && x < y && y <= 2*S);
		return {(x >= 2 * N ? x >> 1 : x) - N, (y > 2 * N ? y >> 1 : y) - N};
	}

	// Returns the split point of the node, such that 1 <= s <= N.
	int get_node_split(point pt) const {
		int a = int(pt);
		assert(1 <= a && a < N);
		return get_node_bounds(pt.c(0))[1];
	}

	int get_node_size(point pt) const {
		auto bounds = get_node_bounds(pt);
		int r = bounds[1] - bounds[0];
		return r > 0 ? r : r + N;
	}
};

} // namespace wala::seg_tree
#line 300 __BASE_FILE__
#endif // endregion

struct game_player {
	std::string S;
	std::string A;
};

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
				// sad, losing for yourself
				nval += ((c == '0') ^ (i + 1 == 2*N)) ? 1 : -1;
				nvals.insert(nval);
			}
		}
		int res = (c == '0') ? *nvals.begin() : *nvals.rbegin();
		auto [it, did_insert] = mem.insert({key, res});
		assert(did_insert);
		return res;
	};

	for (int N = 1; N <= 0; N++) {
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

	auto play_game = [&]() -> void {
	};

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> cards(2*N, 0);
		for (int i = 0; i < N; i++) {
			int a; std::cin >> a; a--;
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

		for (int iter = 0; iter < 2; iter++) {
			std::array<std::set<int>, 2> hands;
			wala::seg_tree::in_order_layout layout(2*N);
			struct seg_t {
				int mi, ma;
				int tot;
			};
			std::vector<seg_t> seg(layout.N * 2);
			auto update_node = [&](wala::seg_tree::point a) -> void {
				seg[a].tot = seg[a.c(0)].tot + seg[a.c(1)].tot;
				seg[a].mi = std::min(seg[a.c(0)].mi, seg[a.c(0)].tot + seg[a.c(1)].mi);
				seg[a].ma = std::max(seg[a.c(0)].ma, seg[a.c(0)].tot + seg[a.c(1)].ma);
			};
			for (int i = 0; i < 2*N; i++) {
				assert(cards[i] == 0 || cards[i] == 1);
				hands[cards[i]].insert(i);

				int v = (cards[i] == 1 ? +1 : -1);
				auto a = layout.get_point(i);
				seg[a].mi = seg[a].ma = seg[a].tot = v;
			}
			for (wala::seg_tree::point a(layout.N-1); a > 0; a--) {
				update_node(a);
			}

			int cur_score = 0;

			for (int turn = 0; turn < N; turn++) {
				int prv_move = -1;
				for (int ply = 0; ply < 2; ply++) {
					int player = leads[turn] ^ ply;
					int move;
					if (iter == 0 || player == 1) {
						if (ply == 1) {
							auto it = std::lower_bound(hands[player].begin(), hands[player].end(), prv_move);
							if (it == hands[player].end()) {
								it = hands[player].begin();
							}
							move = *it;
						} else {
							// ply == 0
							wala::seg_tree::point a(1);
							assert(seg[a].tot == 0);
							while (a < layout.N) {
								if (player == 1) {
									// ma
									if (seg[a.c(0)].ma >= seg[a.c(0)].tot + seg[a.c(1)].ma) a = a.c(0);
									else a = a.c(1);
								} else {
									// mi
									if (seg[a.c(0)].mi <= seg[a.c(0)].tot + seg[a.c(1)].mi) a = a.c(0);
									else a = a.c(1);
								}
							}
							assert(seg[a].tot != 0);
							move = layout.get_leaf_index(a);
						}
						if (iter == 1) {
							std::cout << move+1 << '\n' << std::flush;
						}
					} else {
						std::cin >> move; move--;
					}
					// mark the move as used
					if (ply == 0) {
						prv_move = move;
					} else {
						assert(move != prv_move);
						if ((move > prv_move) == (player == 1)) {
							cur_score++;
						}
					}
					{
						auto a = layout.get_point(move);
						const int INF = 3*N+3;
						seg[a].mi = +INF;
						seg[a].ma = -INF;
						seg[a].tot = 0;
						a.for_parents_up(update_node);
					}
					assert(hands[player].count(move));
					hands[player].erase(move);
				}
			}
			if (iter == 0) {
				std::cout << cur_score << '\n' << std::flush;
			}
		}
	}

	return 0;
}
