#include <bits/stdc++.h>
#include <cassert>



int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::string S; std::cin >> S;
		assert(int(S.size()) == N);
		int l = 0, r = N-1;
		while (l < r) {
			if (S[l] == '0') l++;
			else if (S[r] == '0') r--;
			else {
				assert(S[l] == '1' && S[r] == '1');
				int d = r - l + 1;
				if (d == 1) {
				}
			}
		}
	}

	return 0;
}
