#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int N; cin >> N;
	vector<string> S(N);
	for (int i = 0; i < N; i++) {
		cin >> S[i];
	}

	vector<int> dist(1024*N*N, -1);

	vector<int> q; q.reserve(dist.size());

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (S[i][j] == '@') {
				int cur = i*N+j;
				dist[cur] = 0;
				q.push_back(cur);
			}
		}
	}

	for (int z = 0; z < int(q.size()); z++) {
		for (auto [dx, dy] : {pair<int, int>{-1, 0}, {0, -1}, {1, 0}, {0, 1}}) {
			int cur = q[z];

			int msk = cur / N / N;
			int x = cur / N % N;
			int y = cur % N;
			x += dx;
			y += dy;
			char c = S[x][y];
			if (c == '#') continue;
			if ('A' <= c && c <= 'Z') {
				if (!(msk & (1 << (c - 'A')))) {
					continue;
				}
			}
			if ('a' <= c && c <= 'z') {
				msk |= (1 << (c - 'a'));
			}
			int nxt = (msk * N + x) * N + y;
			if (dist[nxt] != -1) continue;
			dist[nxt] = dist[cur]+1;
			if (c == '$') {
				cout << dist[nxt] << '\n';
				exit(0);
			}
			q.push_back(nxt);
		}
	}
	cout << "IMPOSSIBLE" << '\n';

	return 0;
}
