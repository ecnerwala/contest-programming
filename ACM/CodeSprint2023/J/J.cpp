#include <bits/stdc++.h>

using ld = long double;

struct frac {
	int64_t numer = 0;
	int64_t denom = 1;
	friend bool operator < (const frac& a, const frac& b) {
		return __int128_t(a.numer) * __int128_t(b.denom) < __int128_t(b.numer) * __int128_t(a.denom);
	}

	friend __int128_t numer_sub(const frac& a, const frac& b) {
		return __int128_t(a.numer) * __int128_t(b.denom) - __int128_t(b.numer) * __int128_t(a.denom);
	}

	friend ld sub(frac a, frac b) {
		return ld(numer_sub(a, b)) / ld(a.denom) / ld(b.denom);
	}
};

struct mixed_frac {
	__int128_t int_part = 0;
	frac frac_part;

	mixed_frac() {}

	mixed_frac(__int128_t a, int64_t b) {
		assert(a >= 0);
		int_part = a / b;
		frac_part.numer = int64_t(a % b);
		frac_part.denom = b;
	}

	friend bool operator < (mixed_frac a, mixed_frac b) {
		if (a.int_part != b.int_part) return a.int_part < b.int_part;
		return a.frac_part < b.frac_part;
	}

	friend ld sub(mixed_frac a, mixed_frac b) {
		__int128_t int_d = a.int_part - b.int_part;
		__int128_t s = numer_sub(a.frac_part, b.frac_part);
		__int128_t d = __int128_t(a.frac_part.denom) * __int128_t(b.frac_part.denom);
		if (s < 0 && int_d > 0) {
			int_d --;
			s += d;
		}
		if (s > 0 && int_d < 0) {
			int_d ++;
			s -= d;
		}
		return ld(int_d) + ld(s) / ld(d);
	}
};

int main() {
	using namespace std;
	ios_base::sync_with_stdio(false), cin.tie(nullptr);

	int N; cin >> N;

	std::vector<std::pair<int64_t, int64_t>> A(N);
	for (auto& a : A) {
		cin >> a.first >> a.second;
	}

	std::vector<std::tuple<int64_t, int64_t, int>> A_by_x(N);
	for (int i = 0; i < N; i++) {
		A_by_x[i] = {-A[i].first, -A[i].second, i};
	}
	std::sort(A_by_x.begin(), A_by_x.end());

	// insert x
	ld ans = 1e20;
	std::map<frac, mixed_frac> mp;
	auto eval = [&](auto it, auto jt) -> ld {
		return sub(jt->second, it->second) / sub(jt->first, it->first);
	};
	for (int z = 0; z < N; z++) {
		int i = std::get<2>(A_by_x[z]);
		auto a = A[i];
		auto nx = frac{a.first, a.second};
		auto ny = mixed_frac(__int128_t(a.first) * __int128_t(a.first), a.second);
		auto [it, did_insert] = mp.insert({nx, ny});
		if (!did_insert) {
			it->second = ny;
		}
		while (true) {
			if (it == mp.begin()) break;
			auto pit = std::prev(it);
			if (!(pit->second < it->second)) {
				mp.erase(pit);
				continue;
			}
			if (pit == mp.begin()) break;
			auto ppit = std::prev(pit);
			if (eval(ppit, pit) >= eval(pit, it)) {
				mp.erase(pit);
				continue;
			}
			break;
		}

		while (true) {
			assert(it != mp.end());
			auto nit = std::next(it);
			if (nit == mp.end()) break;
			assert(it->second < nit->second);
			auto nnit = std::next(nit);
			if (nnit == mp.end()) break;
			if (eval(it, nit) >= eval(nit, nnit)) {
				mp.erase(nit);
				continue;
			}
			break;
		}
		auto nit = std::next(it);
		if (nit != mp.end()) {
			ans = std::min(ans, eval(it, nit));
		}
	}

	cout << fixed << setprecision(10) << ans << '\n';

	return 0;
}
