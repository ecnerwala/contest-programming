#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	std::string S;
	std::cin >> S;
	int N = int(S.size());
	std::vector<int> n_locs; n_locs.reserve(N);
	for (int i = 0; i < N; i++) {
		if (S[i] == 'n') n_locs.push_back(i);
	}
	{
		std::array<int, 4> cnt; cnt.fill(0);
		for (int i = 0; i < N; i++) {
			if (S[i] == 'y') {
				cnt[0]++;
			} else if (S[i] == 'u') {
				if (cnt[0]) {cnt[0]--, cnt[1]++;}
			} else if (S[i] == 'n') {
				if (cnt[1]) {
					cnt[1]--, cnt[2]++;
					// mark the last guy as capital N
					assert(n_locs.back() >= i);
					S[n_locs.back()] = 'N';
					S.pop_back();
				}
			} else if (S[i] == 'l') {
				if (cnt[2]) {cnt[2]--, cnt[3]++;}
			} else if (S[i] == 'i') {
				if (cnt[3]) {
					cnt[3]--, cnt[4]++;
				}
			}
		}
	}
	{
		std::array<int, 4> cnt; cnt.fill(0);
		for (int i = 0; i < N; i++) {
			if (S[i] == 'y') {
				cnt[0]++;
			} else if (S[i] == 'u') {
				if (cnt[0]) {cnt[0]--, cnt[1]++;}
			} else if (S[i] == 'n') {
				if (cnt[1]) {
					cnt[1]--, cnt[2]++;
					// mark the last guy as capital N
					assert(n_locs.back() >= i);
					S[n_locs.back()] = 'N';
					S.pop_back();
				}
			} else if (S[i] == 'l') {
				if (cnt[2]) {cnt[2]--, cnt[3]++;}
			} else if (S[i] == 'i') {
				if (cnt[3]) {
					cnt[3]--, cnt[4]++;
				}
			}
		}
	}

	return 0;
}
