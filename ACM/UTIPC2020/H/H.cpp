#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int a = 0, b = 0;
	for (int i = 0; i < 8; i++) {
		string s; cin >> s;
		for (int j = 0; j < 8; j++) {
			if (s[j] == 'R') {
				a |= (1<<i);
				b |= (1<<j);
			}
		}
	}
	cout << __builtin_popcount(255^a) * __builtin_popcount(255^b) << '\n';

	return 0;
}
