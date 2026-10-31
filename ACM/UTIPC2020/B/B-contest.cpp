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

	vector<bool> alive(N*N);

	auto get_par = [&](int a) { while (par[a] >= 0) a = par[a]; return a; };
	auto check_alive = [&](int x, int y) -> bool { return 0 <= x && x < N && 0 <= y && y < N && alive[x*N+y]; };

	std::y_combinator([&](auto self, int cur) -> void {
		std::y_combinator([&](auto self_pts, int seg_ind) -> void {
			if (seg_ind == int(seg[cur].size())) {
				if (cur >= S) {
					if (cur-S < Q) {
						ans[cur-S] = {numCC, numGood};
					}
				} else {
					self(2*cur);
					self(2*cur+1);
				}
				return;
			}

			const int p = seg[cur][seg_ind];
			numCC++;
			alive[p] = true;
			std::y_combinator([&](auto self_merge, int d_merge) -> void {
				if (d_merge == 4) {
					int pPar = get_par(p);
					std::y_combinator([&](auto self_winding, int d_winding) -> void {
						if (d_winding == 4) {
							self_pts(seg_ind+1);
							return;
						}
						const int dx = (d_winding & 1) ? 1 : -1;
						const int dy = (d_winding & 2) ? 1 : -1;
						const int x = p/N, y = p%N;

						assert(check_alive(x, y));
						int delta = [&]() -> int {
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

						numGood -= totWinding[pPar] == 4;
						totWinding[pPar] += delta;
						numGood += totWinding[pPar] == 4;
						self_winding(d_winding+1);
						numGood -= totWinding[pPar] == 4;
						totWinding[pPar] -= delta;
						numGood += totWinding[pPar] == 4;
					})(0);
					return;
				}
				int x = p/N, y = p%N;
				if (d_merge == 0) {
					x++;
				} else if (d_merge == 1) {
					y++;
				} else if (d_merge == 2) {
					x--;
				} else if (d_merge == 3) {
					y--;
				} else assert(false);
				if (!check_alive(x, y)) {
					self_merge(d_merge+1);
					return;
				}
				int a = get_par(p), b = get_par(x*N+y);
				if (a == b) {
					self_merge(d_merge+1);
					return;
				}

				assert(par[a] < 0 && par[b] < 0);
				if (par[a] > par[b]) swap(a, b);
				assert(-par[a] >= -par[b]);
				par[a] += par[b];
				int oldParB = par[b];
				par[b] = a;
				numCC--;

				numGood -= totWinding[b] == 4;

				numGood -= totWinding[a] == 4;
				totWinding[a] += totWinding[b];
				numGood += totWinding[a] == 4;

				self_merge(d_merge+1);

				numGood -= totWinding[a] == 4;
				totWinding[a] -= totWinding[b];
				numGood += totWinding[a] == 4;

				numGood += totWinding[b] == 4;

				numCC++;
				par[b] = oldParB;
				par[a] -= par[b];
			})(0);
			alive[p] = false;
			numCC--;
		})(0);
	})(1);

	for (auto it : ans) {
		cout << it.first << ' ' << it.second << '\n';
	}

	return 0;
}
