#include<bits/stdc++.h>
using namespace std;

using i64 = int64_t;

struct frac {
	i64 num, den;
	frac() : num(0), den(1) {}
	frac(i64 n) : num(n), den(1) {}
	frac(i64 n, i64 d) : num(n), den(d) {
		assert(den);
		if (den < 0) den = -den, num = -num;
		assert(den > 0);
	}

	friend bool operator < (const frac& a, const frac& b) { return a.num * b.den < b.num * a.den; }
	friend bool operator > (const frac& a, const frac& b) { return a.num * b.den > b.num * a.den; }
	friend bool operator >= (const frac& a, const frac& b) { return a.num * b.den >= b.num * a.den; }
	friend bool operator <= (const frac& a, const frac& b) { return a.num * b.den <= b.num * a.den; }
	friend bool operator == (const frac& a, const frac& b) { return a.num * b.den == b.num * a.den; }
	friend bool operator != (const frac& a, const frac& b) { return a.num * b.den != b.num * a.den; }

	friend frac operator + (const frac& a, const frac& b) {
		return frac(a.num * b.den + b.num * a.den, a.den * b.den);
	}
	friend frac operator - (const frac& a, const frac& b) {
		return frac(a.num * b.den - b.num * a.den, a.den * b.den);
	}
};

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	i64 MX, MY; int N, P; cin >> MX >> MY >> N >> P;

	vector<pair<pair<i64, i64>, pair<i64, i64>>> wires;
	for (int i = 0; i < N; i++) {
		i64 x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
		wires.push_back({{x1, y1}, {x2, y2}});
	}

	auto inter_y = [&](i64 x, i64 x1, i64 x2, i64 y1, i64 y2) -> frac {
		if (x2 == x1) {
			return frac(-1);
		}
		return frac(y2 * (x - x1) + y1 * (x2 - x), x2 - x1);
	};

	for (int p = 0; p < P; p++) {
		i64 xlo, ylo, xhi, yhi; cin >> xlo >> ylo >> xhi >> yhi;

		vector<frac> inters;
		for (auto [p1, p2] : wires) {
			auto [x1, y1] = p1;
			auto [x2, y2] = p2;

			auto xlo_y = inter_y(xlo, x1, x2, y1, y2);
			if (ylo <= xlo_y && xlo_y <= yhi) {
				inters.push_back(xlo_y - ylo);
			}

			auto yhi_x = inter_y(yhi, y1, y2, x1, x2);
			if (xlo <= yhi_x && yhi_x <= xhi) {
				inters.push_back((yhi - ylo) + (yhi_x - xlo));
			}

			auto xhi_y = inter_y(xhi, x1, x2, y1, y2);
			if (ylo <= xhi_y && xhi_y <= yhi) {
				inters.push_back((yhi - ylo) + (xhi - xlo) + (yhi - xhi_y));
			}

			auto ylo_x = inter_y(ylo, y1, y2, x1, x2);
			if (xlo <= ylo_x && ylo_x <= xhi) {
				inters.push_back((yhi - ylo) + (xhi - xlo) + (yhi - ylo) + (xhi - ylo_x));
			}
		}
		i64 tot = (yhi - ylo) + (xhi - xlo) + (yhi - ylo) + (xhi - xlo);
		sort(inters.begin(), inters.end());
		if (inters.empty()) {
			cout << "Yes" << '\n';
			continue;
		}
		bool good = true;
		inters.push_back(inters.front() + tot);
		for (int i = 0; i+1 < int(inters.size()); i++) {
			if (inters[i+1] - inters[i] > tot / 2) {
				good = false;
				break;
			}
		}
		cout << (good ? "No" : "Yes") << '\n';
	}

	return 0;
}
