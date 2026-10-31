#include <bits/stdc++.h>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N; std::cin >> N;
	std::string S; std::cin >> S;
	assert(int(S.size()) == N);
	std::vector<int> fail(N+1);
	fail[0] = -1;
	for (int i = 0; i < N; i++) {
		int cnd = fail[i];
		while (cnd != -1 && S[cnd] != S[i]) cnd = fail[cnd];
		fail[i+1] = cnd+1;
	}
	std::cout << (fail[N] == 0 ? "NO" : "YES") << '\n';

	return 0;
}
