#include<bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int N, M; ll S; cin >> N >> M >> S;
	vector<ll> val(M+1);
	val[0] = S;

	for (int i = 0; i < N; i++) {
		ll v; int a, b; cin >> v >> a >> b;
		if (v >= 0) {
			val[b] += v;
		} else {
			val[a-1] += v;
		}
	}


	for (int i = 0; i < M; i++) {
		val[i+1] += val[i];
	}

	for (int i = 0; i <= M; i++) {
		if (val[i] < 0) {
			cout << "YES" << '\n';
			exit(0);
		}
	}
	cout << "NO" << '\n';

	return 0;
}
