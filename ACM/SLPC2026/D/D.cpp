#include <bits/stdc++.h>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	auto solve = [&](std::array<std::vector<int>, 2> A) -> std::vector<std::vector<int>> {
		int N = int(A[0].size());
		assert(N % 8 == 0);
		std::array<std::array<std::vector<int>, 4>, 2> inds;
		for (int i = 0; i < N; i++) {
			bool b0 = (A[0][i] >= N/2) != (i >= N/2);
			bool b1 = (A[1][i] >= N/2) != (i >= N/2);
			inds[i >= N/2][b0 * 2 + b1].push_back(i);
		}
		assert(int(inds[0][1].size()) + int(inds[0][3].size()) == int(inds[1][1].size()) + int(inds[1][3].size()));
		assert(int(inds[0][2].size()) + int(inds[0][3].size()) == int(inds[1][2].size()) + int(inds[1][3].size()));
		if (inds[0][3].size() < inds[1][3].size()) std::swap(inds[0], inds[1]);
		assert(inds[0][3].size() >= inds[1][3].size());
		// 0 has more shared guys, let's just fill it up first
		std::vector<std::vector<int>> res; res.reserve(4);
		std::vector<int> ops;
		while (inds[0][3].size() > inds[1][3].size()) {
			assert(!inds[0][0].empty());
			assert(!inds[1][1].empty());
			assert(!inds[1][2].empty());
			ops.push_back(inds[0][3].back()); inds[0][3].pop_back();
			ops.push_back(inds[1][1].back()); inds[1][1].pop_back();
			ops.push_back(inds[1][2].back()); inds[1][2].pop_back();
			ops.push_back(inds[0][0].back()); inds[0][0].pop_back();
		}
		for (int z = 0; z < 4; z++) {
			assert(inds[0][z].size() == inds[1][z].size());
			while (!inds[0][z].empty()) {
				ops.push_back(inds[1][z].back()); inds[1][z].pop_back();
				ops.push_back(inds[0][z].back()); inds[0][z].pop_back();
			}
		}
		assert(int(ops.size()) == N);
		res.emplace_back(ops.begin(), ops.begin() + (N/2));
		res.emplace_back(ops.begin() + (N/2), ops.end());

		for (int z = 0; z < 2; z++) {
			std::vector<int> los(N/2);
			std::ranges::iota(los, z * (N/2));
			res.emplace_back(std::move(los));
		}
		for (auto& op : res) { std::ranges::sort(op); }
		return res;
	};

	std::mt19937 mt(48);
	for (int iter = 0; iter < 1000; iter++) {
		int N = 1024;
		std::array<std::vector<int>, 2> A;
		for (auto& a : A) {
			a.resize(N);
			std::ranges::iota(a, 0);
			std::ranges::shuffle(a, mt);
		}
		auto res = solve(A);
		for (int z = 0; z < 2; z++) {
			for (auto& v : A[z]) { std::cerr << v << ' '; } std::cerr << '\n';
		}
		for (auto op : res) {
			assert(int(op.size()) * 2 == N);
			for (int z = 0; z < 2; z++) {
				std::vector<int> vals; vals.reserve(op.size());
				for (auto v : op) vals.push_back(A[z][v]);
				std::ranges::sort(vals);
				auto it = vals.begin();
				for (auto v : op) A[z][v] = *(it++);
			}
			for (int z = 0; z < 2; z++) {
				for (auto& v : A[z]) { std::cerr << v << ' '; } std::cerr << '\n';
			}
		}
		for (int i = 0; i < N; i++) {
			assert(A[0][i] == i);
			assert(A[1][i] == i);
		}
		std::cerr << "good " << iter << '\n';
	}

	int N; std::cin >> N;
	std::array<std::vector<int>, 2> A;
	for (auto& a : A) { a.resize(N); for (auto& v : a) { std::cin >> v; v--; } }

	auto res = solve(A);
	std::cout << res.size() << '\n';
	for (auto r : res) {
		std::cerr << r.size() << '\n';
		for (int i = 0; i < int(r.size()); i++) {
			std::cout << r[i]+1 << " \n"[i+1==int(r.size())];
		}
	}

	return 0;
}
