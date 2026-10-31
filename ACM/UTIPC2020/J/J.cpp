#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int N, K; cin >> N >> K;
	vector<int> deg(N);
	for (int i = 0; i < K; i++) {
		int u, v; cin >> u >> v; u--, v--;
		deg[u]++;
		deg[v]++;
	}

	int64_t ans = 0;
	for (int i = 0; i < N; i++) {
		ans += int64_t(deg[i]) * int64_t(N-1 - deg[i]);
	}
	ans = int64_t(N) * (N-1) * (N-2) / 6 - ans / 2;
	cout << ans << '\n';

	return 0;
}
