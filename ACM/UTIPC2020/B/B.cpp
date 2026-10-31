#include<bits/stdc++.h>
using namespace std;

namespace std {

template<class Fun>
	class y_combinator_result {
		Fun fun_;
	public:
		template<class T>
			explicit y_combinator_result(T &&fun): fun_(std::forward<T>(fun)) {}

		template<class ...Args>
			decltype(auto) operator()(Args &&...args) {
				return fun_(std::ref(*this), std::forward<Args>(args)...);
			}
	};

template<class Fun>
	decltype(auto) y_combinator(Fun &&fun) {
		return y_combinator_result<std::decay_t<Fun>>(std::forward<Fun>(fun));
	}

} // namespace std

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int N, M; cin >> N >> M;

	const int S = 1 << 16;
	vector<vector<int>> seg(2*S);
	int Q = 0;

	{
		vector<int> alive(N*N, -1);
		for (int z = 0; z < M; z++) {
			char op; cin >> op;
			if (op == '?') {
				Q++;
			} else if (op == '!') {
				int x, y; cin >> x >> y; x--, y--;
				int cur = x*N+y;
				if (alive[cur] == -1) {
					alive[cur] = Q;
				} else {
					for (int a = S+alive[cur], b = S+Q; a < b; a /= 2, b /= 2) {
						if (a & 1) seg[a++].push_back(cur);
						if (b & 1) seg[--b].push_back(cur);
					}
					alive[cur] = -1;
				}
			} else assert(false);
		}

		for (int cur = 0; cur < int(alive.size()); cur++) {
			if (alive[cur] != -1) {
				for (int a = S+alive[cur], b = S+Q; a < b; a /= 2, b /= 2) {
					if (a & 1) seg[a++].push_back(cur);
					if (b & 1) seg[--b].push_back(cur);
				}
				alive[cur] = -1;
			}
		}
	}

	vector<pair<int, int>> ans(Q);

	vector<int> par(N*N, -1);
	vector<int> totWinding(N*N, 0);

	int numCC = 0;
	int numGood = 0;

	vector<int> alive(N*N);

	auto get_par = [&](int a) { while (par[a] >= 0) a = par[a]; return a; };
	auto check_alive = [&](int x, int y) -> bool { return 0 <= x && x < N && 0 <= y && y < N && alive[x*N+y]; };

	std::y_combinator([&](auto self, int cur) -> void {
		vector<pair<int*, int>> to_undo;
		auto save_int = [&](int& a) {
			to_undo.emplace_back(&a, a);
		};

		for (int p : seg[cur]) {
			save_int(numCC);
			save_int(numGood);
			save_int(alive[p]);

			numCC++;
			alive[p] = true;
			assert(par[p] == -1);

			int deltaWinding = 0;
			{
				const int x = p/N, y = p%N;
				assert(check_alive(x, y));
				for (int dx : {-1, 1}) {
					for (int dy : {-1, 1}) {
						deltaWinding += [&]() -> int {
							bool ax = check_alive(x+dx, y);
							bool ay = check_alive(x, y+dy);
							bool axy = check_alive(x+dx, y+dy);
							if (!ax && !ay) {
								return +1; // +1 for yourself
							} else if (ax && ay) {
								if (axy) {
									return 0 - (-1);
								} else {
									return (-1) - 2;
								}
							} else {
								assert(ax + ay == 1);
								if (axy) {
									return (-1) - 0;
								} else {
									return 0 - (1);
								}
							}
						}();
					}
				}
			}

			save_int(totWinding[p]);
			totWinding[p] = deltaWinding;
			numGood += totWinding[p] == 4;

			for (auto [dx, dy] : {pair<int, int>{0, -1}, {-1, 0}, {0, 1}, {1, 0}}) {
				int x = p/N+dx, y = p%N+dy;
				if (!check_alive(x, y)) {
					continue;
				}
				int a = get_par(p), b = get_par(x*N+y);
				if (a == b) {
					continue;
				}

				if (par[a] > par[b]) swap(a, b);

				save_int(par[a]);
				save_int(par[b]);
				par[a] += par[b];
				par[b] = a;
				numCC--;

				numGood -= totWinding[b] == 4;
				numGood -= totWinding[a] == 4;

				save_int(totWinding[a]);
				totWinding[a] += totWinding[b];

				numGood += totWinding[a] == 4;
			}
		}

		if (cur >= S) {
			if (cur-S < Q) {
				ans[cur-S] = {numCC, numGood};
			}
		} else {
			self(2*cur);
			self(2*cur+1);
		}

		reverse(to_undo.begin(), to_undo.end());
		for (auto& it : to_undo) {
			*it.first = it.second;
		}
	})(1);

	for (auto it : ans) {
		cout << it.first << ' ' << it.second << '\n';
	}

	return 0;
}
