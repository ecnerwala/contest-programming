#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	auto test = [&](int N, int A, int B) -> void {
	int N, A, B; std::cin >> N >> A >> B;
	int TURNS = ((B - A) * N + A-1) / A;
	int gap_size = (N - 1) / (TURNS - 1);
	assert(gap_size >= 1);
	int big_gaps = (N - 1) % (TURNS - 1);
	std::vector<int> is_gap(N, false);
	{
		int cur = 0;
		is_gap[cur] = true;
		for (int i = 0; i < TURNS - 1; i++) {
			cur += gap_size + (i < big_gaps);
			is_gap[cur] = true;
		}
		assert(cur == N-1);
	}

	std::vector<int> filled(N, false);
	int num_filled = 0;
	while (num_filled < N) {
		int l, r; std::cin >> l >> r; l--;
		int num_miss = (B - A) * (r - l) / A;
		for (int i = l; i < r; i++) {
			bool v;
			if (is_gap[i]) {
				if (num_miss > 0) v = false;
				else v = true;
				num_miss--;
			} else {
				v = true;
			}
			num_filled -= filled[i];
			filled[i] = v;
			num_filled += filled[i];
			std::cout << v;
		}
		assert(num_miss >= -1);
		std::cout << '\n' << std::flush;
	}
	};

	int N, A, B; std::cin >> N >> A >> B;
	int TURNS = ((B - A) * N + A-1) / A;
	int gap_size = (N - 1) / (TURNS - 1);
	assert(gap_size >= 1);
	int big_gaps = (N - 1) % (TURNS - 1);
	std::vector<int> is_gap(N, false);
	{
		int cur = 0;
		is_gap[cur] = true;
		for (int i = 0; i < TURNS - 1; i++) {
			cur += gap_size + (i < big_gaps);
			is_gap[cur] = true;
		}
		assert(cur == N-1);
	}

	std::vector<int> filled(N, false);
	int num_filled = 0;
	while (num_filled < N) {
		int l, r; std::cin >> l >> r; l--;
		int num_miss = (B - A) * (r - l) / A;
		for (int i = l; i < r; i++) {
			bool v;
			if (is_gap[i]) {
				if (num_miss > 0) v = false;
				else v = true;
				num_miss--;
			} else {
				v = true;
			}
			num_filled -= filled[i];
			filled[i] = v;
			num_filled += filled[i];
			std::cout << v;
		}
		assert(num_miss >= -1);
		std::cout << '\n' << std::flush;
	}

	return 0;
}
