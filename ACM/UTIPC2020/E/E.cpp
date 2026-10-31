#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);

	int N, M; cin >> N >> M;
	vector<vector<int>> adj(N);
	for (int e = 0; e < M; e++) {
		int u, v; cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}

	vector<vector<double>> costs(1, vector<double>(N));
	int P; cin >> P;
	for (int p = 0; p < P; p++) {
		int n; cin >> n;
		costs[0][n]++;
	}

	vector<map<int, double>> dist(N);
	priority_queue<pair<double, pair<int, int>>, vector<pair<double, pair<int, int>>>, greater<pair<double, pair<int, int>>>> pq;
	pq.push({dist[0][0] = 0, {0, 0}});

	while (!pq.empty()) {
		double d = pq.top().first;
		int t = pq.top().second.first;
		int cur = pq.top().second.second;
		pq.pop();

		if (d > dist[cur][t]) continue;

		if (cur == N-1) {
			cout << fixed << setprecision(10) << d << '\n';
			exit(0);
		}
		assert(t < int(costs.size()));
		t++;
		if (t == int(costs.size())) {
			costs.emplace_back(N, 0.);
			for (int i = 0; i < N; i++) {
				double v = costs[t-1][i] / int(adj[i].size());
				for (int j : adj[i]) {
					costs[t][j] += v;
				}
			}
		}

		for (int nxt : adj[cur]) {
			double nd = d + costs[t][nxt];
			auto it = dist[nxt].find(t);
			if (it == dist[nxt].end() || nd < it->second) {
				pq.push({dist[nxt][t] = nd, {t, nxt}});
			}
		}
	}

	assert(false);

	return 0;
}
