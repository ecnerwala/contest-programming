#include <bits/stdc++.h>

int main() {
	using namespace std;
	ios_base::sync_with_stdio(false), cin.tie(nullptr);

	int N; int64_t L; double P; cin >> N >> L >> P;

	double log_P = -std::log(P);
	assert(log_P > 0);

	std::vector<double> A; A.reserve(N);
	for (int i = 0; i < N; i++) {
		int s; cin >> s;
		if (s == 1) continue;
		A.push_back(std::log(std::log(s)) / log_P);
	}
	N = int(A.size());
	if (N == 0) {
		cout << 1 << '\n';
		exit(0);
	}
	std::sort(A.begin(), A.end());
	std::reverse(A.begin(), A.end());

	// subtract total size L
	std::vector<int64_t> floor_A(N);
	for (int i = 0; i < N; i++) {
		floor_A[i] = int64_t(std::floor(A[i]));
	}

	std::vector<int64_t> num_sub(N);
	for (int i = 1; L >= i && i <= N; i++) {
		int64_t num_ops = L / i;
		if (i < N) num_ops = std::min(num_ops, floor_A[i-1] - floor_A[i]);
		num_sub[i-1] += num_ops;
		L -= num_ops * i;
	}
	//assert(L <= N);

	for (int i = N-1; i > 0; i--) {
		num_sub[i-1] += num_sub[i];
	}

	for (int i = 0; i < N; i++) {
		A[i] -= double(num_sub[i]);
	}

	std::sort(A.begin(), A.end());
	std::reverse(A.begin(), A.end());

	for (int i = 0; i < L; i++) {
		A[i] --;
	}

	double res = 0;
	for (int i = 0; i < N; i++) {
		res += std::exp(A[i] * log_P);
	}
	cout << fixed << setprecision(10) << std::exp(-res) << '\n';

	return 0;
}
