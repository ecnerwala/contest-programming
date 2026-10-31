#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int N, K; cin >> N >> K;
	vector<int> C(N);
	for (int i = 0; i < N; i++) {
		cin >> C[i];
	}

	auto num_jumps = [&](int d) -> int {
		assert(d > 0);
		int i = 0;
		int res = 0;
		while (i < N-1) {
			int j = int(upper_bound(C.begin()+i, C.end(), C[i]+d)-C.begin())-1;
			if (j == i) return N;
			i = j;
			res++;
		}
		return res;
	};

	int mi = 0;
	int ma = C.back()+1;
	while (ma - mi > 1) {
		int md = (mi + ma) / 2;
		if (num_jumps(md) < K) {
			ma = md;
		} else {
			mi = md;
		}
	}
	if (num_jumps(mi) == K) {
		cout << mi << '\n';
	} else {
		cout << -1 << '\n';
	}

	return 0;
}
