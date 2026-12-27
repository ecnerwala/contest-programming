#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	return 0;
}

// This is rank 2: c_i = k * (c_{i-1} + c_{i+1}) for some (possibly zero) k
// We pick fractions c_i
