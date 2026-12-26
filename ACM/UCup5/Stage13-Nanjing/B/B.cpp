#include <bits/stdc++.h>
#include <cassert>

namespace kactl {
using namespace std;
using ll = int64_t;
struct Line {
	mutable ll k, m, p;
	bool operator<(const Line& o) const { return k < o.k; }
	bool operator<(ll x) const { return p < x; }
};

struct LineContainer : multiset<Line, less<>> {
	// (for doubles, use inf = 1/.0, div(a,b) = a/b)
	static const ll inf = LLONG_MAX;
	ll div(ll a, ll b) { // floored division
		return a / b - ((a ^ b) < 0 && a % b); }
	bool isect(iterator x, iterator y) {
		if (y == end()) return x->p = inf, 0;
		if (x->k == y->k) x->p = x->m > y->m ? inf : -inf;
		else x->p = div(y->m - x->m, x->k - y->k);
		return x->p >= y->p;
	}
	void add(ll k, ll m) {
		auto z = insert({k, m, 0}), y = z++, x = y;
		while (isect(y, z)) z = erase(z);
		if (x != begin() && isect(--x, y)) isect(x, y = erase(y));
		while ((y = x) != begin() && (--x)->p >= y->p)
			isect(x, erase(y));
	}
	ll query(ll x) {
		assert(!empty());
		auto l = *lower_bound(x);
		return l.k * x + l.m;
	}
};
}

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N, K, Q; std::cin >> N >> K >> Q;
		std::vector<int64_t> A(N);
		for (auto& a : A) std::cin >> a;

		assert(K > 0);
		int64_t min_hub = *std::max_element(A.begin(), A.end());
		std::vector<int> is_hub(N);
		for (int k = 0; k < K; k++) {
			int p; std::cin >> p; p--;
			is_hub[p] = true;
			min_hub = std::min(min_hub, A[p]);
		}
		std::cerr << "min_hub " << min_hub << '\n';
		int64_t min_pt = *std::min_element(A.begin(), A.end());

		std::vector<int64_t> cost(N);
		std::vector<int64_t> pref(N+1);
		pref[0] = 0;
		for (int i = 0; i < N; i++) {
			cost[i] = A[i] * A[(i+1)%N];
			pref[i+1] = pref[i] + cost[i];
		}

		std::vector<int64_t> hub(N);
		for (int i = 0; i < N; i++) {
			hub[i] = A[i] * min_hub;
			if (is_hub[i]) {
				assert(A[i] >= min_hub);
				hub[i] = std::min(hub[i], min_pt * (A[i] + min_hub));
			}
		}
		for (int z = 0; z < 2; z++) {
			for (int i = 0; i < N; i++) {
				int j = (i+1)%N;
				hub[j] = std::min(hub[j], hub[i] + cost[i]);
			}
		}
		for (int z = 0; z < 2; z++) {
			for (int i = N-1; i >= 0; i--) {
				int j = (i+1)%N;
				hub[i] = std::min(hub[i], hub[j] + cost[i]);
			}
		}

		std::vector<int64_t> ans(Q, -1);
		std::vector<std::vector<std::pair<int64_t, int>>> hub_queries(N);
		for (int q = 0; q < Q; q++) {
			int u, v; std::cin >> u >> v; u--, v--;
			assert(u != v);
			if (is_hub[u] && is_hub[v]) {
				ans[q] = std::min({A[u] * A[v], min_pt * (A[u] + A[v])});
			} else if (!is_hub[u] && !is_hub[v]) {
				if (u > v) std::swap(u, v);
				assert(u < v);
				ans[q] = std::min({pref[v] - pref[u], pref[N] - pref[v] + pref[u], hub[u] + hub[v]});
			} else {
				if (is_hub[u]) std::swap(u, v);
				assert(!is_hub[u]);
				assert(is_hub[v]);
				ans[q] = hub[u] + hub[v];
				hub_queries[u].push_back({A[v], q});
			}
		}

		for (int z = 0; z < 2; z++) {
			kactl::LineContainer lc;
			int64_t p = 0;
			for (int i = 0; i < N; i++) {
				lc.add(A[i], 0);
				p += A[i] * A[(i+1)%N];
			}
			for (int i = 0; i < N; i++) {
				lc.add(A[i], p);
				for (auto [x, q] : hub_queries[i]) {
					int64_t cnd = p - lc.query(-x);
					std::cerr << "cnd " << q << ' ' << i << ' ' << x << ' ' << cnd << '\n';
					ans[q] = std::min(ans[q], cnd);
				}
				p += A[i] * A[(i+1)%N];
			}
			std::reverse(A.begin(), A.end());
			std::reverse(hub_queries.begin(), hub_queries.end());
		}
		for (int q = 0; q < Q; q++) {
			std::cout << ans[q] << '\n';
		}
	}

	return 0;
}
