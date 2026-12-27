#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int D; std::cin >> D;
	std::vector<int> C(D);
	for (auto& c : C) std::cin >> c;

	return 0;
}

// We just count Euler tours?
// Without the mod D condition, we have prod (C_i + C_{i+1} - 1)!
//
// We just have C_0 roots and C_0 - 1 things at depth D? And then exactly 1 cyclic shift works.
