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

	std::vector<int> first_pred(N, -1);
	std::vector<int> last_pred(N, -1);

	for (auto [u, v] : edges) {
		int iu = invA[u], iv = invA[v];
		if (iu > iv) {
			std::swap(iu, iv);
			std::swap(u, v);
		}
		if (first_pred[iv] == -1 || iu < first_pred[iv]) first_pred[iv] = iu;
		if (last_pred[iv] == -1 || iu > last_pred[iv]) last_pred[iv] = iu;
	}

	assert(first_pred[0] == -1);
	assert(last_pred[0] == -1);
	for (int i = 1; i < N; i++) {
		assert(first_pred[i] != -1);
		assert(last_pred[i] != -1);
		assert(0 <= first_pred[i] && first_pred[i] <= last_pred[i] && last_pred[i] <= i-1);
	}

	std::vector<int> dp(N+1, -1);
	dp[0] = 0;
	//std::vector<int> stk; stk.reserve(N);
	for (int i = 0; i < N; i++) {
		if (dp[i] == -1) continue;
		//stk.clear();
		//stk.push_back(i);
		for (int j = i+1; j <= N; j++) {
			if (j == N || first_pred[j] >= first_pred[i]) {
				dp[j] = std::max(dp[j], dp[i] + 1);
			}
			if (j == N) break;
			// try to add j
			if (first_pred[j] < i) {
				break;
			}
			/*
			int bread_par = last_pred[j];
			while (!stk.empty() && stk.back() != bread_par) {
				stk.pop_back();
			}
			if (stk.empty()) break;
			stk.push_back(j);
			*/
		}
	}

	cout << N - dp[N] << '\n';

	return 0;
}
