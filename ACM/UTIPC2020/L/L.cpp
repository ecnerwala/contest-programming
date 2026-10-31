#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int N; int64_t M; cin >> N >> M;
	int64_t diff = 0;
	for (int i = 0; i < N; i++) {
		int64_t A; cin >> A;
		diff = gcd(diff, A-1);
	}

	while (diff % 2 == 0) diff /= 2;

	int64_t ans = 0;
	auto checkFac = [&](int64_t f) {
		if (f % 2 == 0) return;
		for (; f < M; f *= 2) {
			ans += M - f;
		}
	};
	for (int64_t i = 1; i * i <= diff; i++) {
		if (diff % i == 0) {
			checkFac(i);
			if (i < diff/i) checkFac(diff/i);
		}
	}
	cout << ans << '\n';

	return 0;
}
