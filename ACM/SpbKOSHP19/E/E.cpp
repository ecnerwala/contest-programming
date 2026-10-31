#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int N; cin >> N;
	int a = 0, b = N-1;
	int M = 0;
	vector<int> X(N);
	for (int i = 0; i < N; i++) {
		int v; cin >> v;
		if (v == 0) {
			X[i] = 1 << a;
			a++;
		} else {
			X[i] = v * (1 << b);
			M += (1 << b);
			b--;
		}
	}
	cout << M << '\n';
	for (int i = 0; i < N; i++) {
		cout << X[i] << " \n"[i+1==N];
	}

	return 0;
}
