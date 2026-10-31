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

	for (auto [u, v] : edges) {
		int iu = invA[u], iv = invA[v];
		if (iu > iv) {
			std::swap(iu, iv);
			std::swap(u, v);
		}
		if (first_pred[iv] == -1 || iu < first_pred[iv]) first_pred[iv] = iu;
	}

	assert(first_pred[0] == -1);
	for (int i = 1; i < N; i++) {
		assert(first_pred[i] != -1);
	}

	int first_pred_bound = N;
	int index_bound = N;
	int num_bread = 0;
	for (int i = N-1; i >= 0; i--) {
		if (i <= index_bound && first_pred[i] <= first_pred_bound) {
			// this guy is non-bread
			first_pred_bound = std::min(first_pred_bound, first_pred[i]);
		} else {
			num_bread++;
			index_bound = std::min(index_bound, first_pred[i]);
		}
	}
	cout << num_bread << '\n';

	return 0;
}
