#include <bits/stdc++.h>

int main() {
	using namespace std;
	ios_base::sync_with_stdio(false), cin.tie(nullptr);

	int N, M; cin >> N >> M;
	std::vector<std::array<int, 2>> edges(M);
	for (auto& [u, v] : edges) {
		cin >> u >> v; u--, v--;
	}

	std::vector<int> A(N);
	for (auto& a : A) { cin >> a; a--; }
	std::vector<int> invA(N);
	for (int i = 0; i < N; i++) invA[A[i]] = i;

	std::vector<std::vector<int>> preds(N);
	for (auto [u, v] : edges) {
		int iu = invA[u], iv = invA[v];
		if (iu > iv) {
			std::swap(iu, iv);
			std::swap(u, v);
		}
		preds[iv].push_back(iu);
	}

	std::vector<int> stk; stk.reserve(N);
	std::vector<bool> in_stack(N, false);

	std::vector<std::pair<int, int>> non_bread_stk; non_bread_stk.reserve(N+1);
	non_bread_stk.push_back({-1, -1});

	// We build a tree with several roots
	// Each root must be non-bread, and if a vertex is bread, its children are also bread
	std::vector<int> roots; roots.reserve(N+1);
	std::vector<std::vector<int>> ch(N+1);

	for (int i = 0; i < N; i++) {
		bool can_bread = true;
		int first_pred;
		int last_pred;
		if (i == 0) {
			assert(preds[i].empty());
			last_pred = -1;
			first_pred = -1;
		} else {
			if (preds[i].empty()) {
				// No solution
				assert(false);
			}
			first_pred = preds[i][0];
			last_pred = preds[i][0];
			for (int p : preds[i]) {
				if (!in_stack[p]) {
					can_bread = false;
				}
				if (p < first_pred) {
					first_pred = p;
				}
				if (p > last_pred) {
					last_pred = p;
				}
			}
		}
		while (!stk.empty() && stk.back() != last_pred) {
			in_stack[stk.back()] = false;
			stk.pop_back();
		}
		stk.push_back(i);
		in_stack[i] = true;

		while (non_bread_stk.back().second > first_pred) {
			if (non_bread_stk.size() == 1) {
				// No solution
				assert(false);
			}
			// that guy can't actually be non-bread
			non_bread_stk.pop_back();
		}
		if (!can_bread) {
			while (non_bread_stk.size() > 1) {
				ch[i].push_back(non_bread_stk.back().first);
				non_bread_stk.pop_back();
			}
		} else {
			while (non_bread_stk.back().first > first_pred) {
				if (non_bread_stk.size() == 1) {
					// Actually, we can't be bread
					can_bread = false;
					break;
				}
				ch[i].push_back(non_bread_stk.back().first);
				non_bread_stk.pop_back();
			}
		}
		if (!can_bread) {
			assert(non_bread_stk.size() == 1);
			non_bread_stk.pop_back();
			roots.push_back(i);
		}
		non_bread_stk.push_back({i, first_pred});
	}
	while (non_bread_stk.size() > 1) {
		ch[N].push_back(non_bread_stk.back().first);
		non_bread_stk.pop_back();
	}
	assert(non_bread_stk.size() == 1);
	non_bread_stk.pop_back();
	roots.push_back(N);

	std::vector<bool> must_non_bread(N+1, false);
	for (int r : roots) {
		must_non_bread[r] = true;
	}
	std::vector<bool> can_non_bread(N+1, false);
	for (int i = N; i >= 0; i--) {
		if (must_non_bread[i]) {
			can_non_bread[i] = true;
		}
		if (can_non_bread[i]) {
			for (int c : ch[i]) {
				can_non_bread[c] = true;
			}
		} else {
			ch[i].clear();
		}
	}

	int max_bread = N + 1 - int(roots.size());
	cerr << "max_bread = " << max_bread << '\n';

	int min_bread = 0;
	for (int i = 0; i < N; i++) {
		if (!can_non_bread[i]) min_bread++;
	}
	cerr << "min_bread = " << min_bread << '\n';

	using mnum = uint64_t;
	std::vector<mnum> non_bread_ways(N+1);
	mnum tot_ways = 1;
	for (int i = 0; i <= N; i++) {
		if (!can_non_bread[i]) {
			non_bread_ways[i] = 0;
		} else {
			non_bread_ways[i] = 1;
			for (int c : ch[i]) {
				non_bread_ways[i] *= 1 + non_bread_ways[c];
			}
		}
		if (must_non_bread[i]) {
			tot_ways *= non_bread_ways[i];
		}
	}
	cerr << "tot_ways = " << tot_ways << '\n';

	cout << min_bread << '\n';

	return 0;
}
