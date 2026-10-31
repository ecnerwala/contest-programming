#include <bits/stdc++.h>

int main() {
	using namespace std;
	ios_base::sync_with_stdio(false), cin.tie(nullptr);

	int N; cin >> N;
	std::vector<int> A(N);
	for (auto& a : A) cin >> a;

	struct inter_t {
		int l, r;
		int mi, ma;
	};

	std::vector<std::vector<inter_t>> inters(N+1);

	for (int i = 0; i+1 < N; i++) {
		inter_t cnd{i, i+1, std::min(A[i], A[i+1]), std::max(A[i], A[i+1])};
		int v = cnd.ma - cnd.mi;
		if (v > N) continue;
		inters[v].push_back(cnd);
	}

	std::vector<int> firsts; firsts.reserve(N);
	for (int v = 0; int(firsts.size()) < N && v <= N; v++) {
		for (int z = 0; int(firsts.size()) < N && z < int(inters[v].size()); z++) {
			auto cnd = inters[v][z];
			firsts.push_back(cnd.ma - cnd.mi);
			if (cnd.r + 1 < N) {
				cnd.r++;
				cnd.mi = std::min(cnd.mi, A[cnd.r]);
				cnd.ma = std::max(cnd.ma, A[cnd.r]);
				int x = cnd.ma - cnd.mi;
				if (x <= N) inters[x].push_back(cnd);
			}
		}
	}
	bool good = true;
	if (int(firsts.size()) < N) {
		good = false;
	} else {
		for (int i = 0; i < N; i++) {
			if (firsts[i] > i+1) good = false;
		}
	}
	cout << (good ? "stable" : "unstable") << '\n';

	return 0;
}
