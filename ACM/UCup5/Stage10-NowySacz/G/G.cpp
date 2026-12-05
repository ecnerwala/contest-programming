#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N, M, R, C; std::cin >> N >> M >> R >> C; R--, C--;
	std::vector<std::string> G(N);
	for (auto& r : G) {
		r.reserve(M);
		std::cin >> r;
		assert(int(r.size()) == M);
	}

	const int ST = (R * M + C);
	const int V = N * M;
	std::vector<int> vis(V, 0);
	// returns how much extra this guy wants
	const std::array<int, 4> mx{-1, 0, +1, 0};
	const std::array<int, 4> my{0, -1, 0, +1};
	const std::array<char, 4> mv{'G', 'L', 'D', 'P'};
	std::string ops; ops.reserve(8 * V + 4);
	int v_st = [&](this auto&& self, int cur) -> int {
		char c = G[cur/M][cur%M];
		assert(c != 'X');
		assert(!vis[cur]);
		vis[cur] = true;
		int v = c - '0';
		for (int dir = 0; dir < 4; dir++) {
			int nx = cur / M + (mx[dir]);
			int ny = cur % M + (my[dir]);
			if (!(0 <= nx && nx < N && 0 <= ny && ny < M)) continue;
			int nxt = nx * M + ny;
			if (G[nx][ny] == 'X' || vis[nxt]) continue;
			ops.push_back(mv[dir]);
			int cnt = self(nxt);
			// add on our trip into there
			cnt++, cnt %= 3;
			ops.push_back(mv[dir^2]);
			v++, v %= 3;
			while (cnt != 0) {
				ops.push_back(mv[dir]);
				cnt++, cnt %= 3;
				ops.push_back(mv[dir^2]);
				v++, v %= 3;
			}
		}
		return v;
	}(ST);
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			if (G[i][j] != 'X' && G[i][j] != '0' && !vis[i*M+j]) {
				std::cout << "NIE" << '\n';
				exit(0);
			}
		}
	}
	if (v_st == 1) {
		// visit something 3 more times
		int cur = ST;
		for (int dir = 0; dir < 4; dir++) {
			int nx = cur / M + (mx[dir]);
			int ny = cur % M + (my[dir]);
			if (!(0 <= nx && nx < N && 0 <= ny && ny < M)) continue;
			if (G[nx][ny] == 'X') continue;
			ops.push_back(mv[dir]);
			ops.push_back(mv[dir^2]);
			ops.push_back(mv[dir]);
			ops.push_back(mv[dir^2]);
			ops.push_back(mv[dir]);
			v_st = 0;
			break;
		}
	}
	if (v_st == 0) {
		std::cout << ops << '\n';
	} else {
		std::cout << "NIE" << '\n';
	}

	return 0;
}
