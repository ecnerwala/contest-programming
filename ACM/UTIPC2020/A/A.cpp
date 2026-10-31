#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int N, C, K; cin >> N >> C >> K;
	vector<vector<int>> inds(C);
	for (int i = 0; i < N; i++) {
		int c; cin >> c; c--;
		inds[c].push_back(i);
	}
	int ans = 0;
	for (const auto& A : inds) {
		for (int l = 0, r = 0; r < int(A.size()); l++) {
			while (r < int(A.size()) && (A[r]-A[l]+1) - (r-l+1) <= K) {
				ans = max(ans, r-l+1);
				r++;
			}
		}
	}
	cout << ans << '\n';

	return 0;
}
