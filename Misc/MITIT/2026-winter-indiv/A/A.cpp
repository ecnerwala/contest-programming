#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N);
		for (auto& a : A) std::cin >> a;

		auto res = [&]() -> std::optional<std::vector<int>> {
		}();
		if (res) {
			const auto& v = *res;
			assert(!v.empty());
			std::cout << v.size() << '\n';
		}
	}

	return 0;
}
