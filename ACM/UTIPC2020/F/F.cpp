#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int K; cin >> K;
	K++;
	cout << K + K / 2 << '\n';
	for (int i = 0; i < K; i++) {
		if (i % 2 == 0) {
			if (i == 0) {
				cout << 0 << '\n';
			} else {
				cout << 2 << ' ' << 2 << ' ' << i/2 << ' ' << 3 << ' ' << i/2 << '\n';
			}
		} else {
			if (i == 1) {
				cout << 1 << ' ' << 2 << ' ' << 1 << '\n';
				cout << 1 << ' ' << 3 << ' ' << 1 << '\n';
			} else {
				cout << 2 << ' ' << 2 << ' ' << i/2+1 << ' ' << 3 << ' ' << i/2 << '\n';
				cout << 2 << ' ' << 2 << ' ' << i/2 << ' ' << 3 << ' ' << i/2+1 << '\n';
			}
		}
	}

	return 0;
}
