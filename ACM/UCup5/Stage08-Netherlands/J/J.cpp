#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	auto test = [&](int N, int A, int B) -> void {
		int TURNS = ((B - A) * N + B-1) / B;
		std::vector<int> is_gap(N, false);
		int max_pref = 0;
		int cur_pref = 0;
		int cur_turns = 0;
		for (int i = 0; i < N; i++) {
			cur_pref -= A;
			if (cur_pref < max_pref - B) {
				cur_pref += B;
				is_gap[i] = false;
			} else {
				is_gap[i] = true;
				cur_turns++;
			}
			max_pref = std::max(max_pref, cur_pref);
		}
		if (TURNS == 1) return;
		std::cerr << "test " << N << ' ' << A << ' ' << B << '\n';
		int gap_size = (N - 1) / (TURNS - 1);
		assert(gap_size >= 1);
		int big_gaps = (N - 1) % (TURNS - 1);
		{
			int cur = 0;
			is_gap[cur] = true;
			for (int i = 0; i < TURNS - 1; i++) {
				cur += gap_size + (i < big_gaps);
				is_gap[cur] = true;
			}
			assert(cur == N-1);
		}

		for (int l = 0; l < N; l++) {
			for (int r = l+1; r <= N; r++) {
				int num_miss = (B - A) * (r - l) / B;
				for (int i = l; i < r; i++) {
					if (is_gap[i]) {
						num_miss--;
					} else {
					}
				}
				assert(num_miss >= -1);
			}
		}
	};

	for (int N = 1; N <= 100; N++) {
		std::cerr << "testing " << N << '\n';
		for (int B = 2; B <= 100; B++) {
			for (int A = 1; A < B; A++) {
				test(N, A, B);
			}
		}
	}

	int N, A, B; std::cin >> N >> A >> B;
	int TURNS = ((B - A) * N + B-1) / B;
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
		int num_miss = (B - A) * (r - l) / B;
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
