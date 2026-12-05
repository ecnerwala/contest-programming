#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int N; std::cin >> N;
	std::vector<int> A(N);
	for (auto& a : A) { std::cin >> a; a--; }
	std::vector<int> pref(N+1);
	for (int i = 0; i < N; i++) pref[i+1] = pref[i] + (A[i] == i);

	std::vector<std::pair<int, int>> fix; fix.reserve(N);
	for (int i = 0; i < N; i++) {
		fix.push_back({i + A[i], std::abs(i - A[i])});
	}
	std::sort(fix.begin(), fix.end());

	int ans = 0;
	for (int i = 0, j = 0; i < int(fix.size()); i = j) {
		while (j < int(fix.size()) && fix[j].first == fix[i].first) {
			int d = fix[j].second;
			int lo = (fix[j].first - d) / 2;
			int hi = (fix[j].first + d) / 2;
			ans = std::max(ans, (j - i + 1) - (pref[hi+1] - pref[lo]));
			j++;
		}
	}
	ans += pref[N];
	std::cout << ans << '\n';

	return 0;
}
