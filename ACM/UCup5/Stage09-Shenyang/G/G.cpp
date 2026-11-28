#include <bits/stdc++.h>
#include <cassert>

#if 1 // region https://github.com/ecnerwala/cp-book (`scripts/bundle.py geometry/point.hpp`)
#include <complex>
#include <tuple>
#include <istream>
#include <ostream>
#include <numeric>
#line 2 "/home/andrew/dev/cp-book/src/geometry/point.hpp"

#line 8 "/home/andrew/dev/cp-book/src/geometry/point.hpp"

namespace wala {

template <typename T, typename AreaT=T> struct Point {
public:
	T x, y;
	Point() : x(0), y(0) {}
	Point(T x_, T y_) : x(x_), y(y_) {}
	template <typename U, typename V> explicit Point(const Point<U, V>& p) : x(p.x), y(p.y) {}
	Point(const std::pair<T, T>& p) : x(p.first), y(p.second) {}
	Point(const std::complex<T>& p) : x(real(p)), y(imag(p)) {}
	explicit operator std::pair<T, T> () const { return std::pair<T, T>(x, y); }
	explicit operator std::complex<T> () const { return std::complex<T>(x, y); }
	auto as_pair() const { return std::pair<T, T>(*this); }
	auto as_complex() const { return std::complex<T>(*this); }

	friend std::ostream& operator << (std::ostream& o, const Point& p) { return o << '(' << p.x << ',' << p.y << ')'; }
	friend std::istream& operator >> (std::istream& i, Point& p) { return i >> p.x >> p.y; }
	friend bool operator == (const Point& a, const Point& b) { return a.x == b.x && a.y == b.y; }
	friend bool operator != (const Point& a, const Point& b) { return !(a==b); }

	Point operator + () const { return Point(+x, +y); }
	Point operator - () const { return Point(-x, -y); }

	Point& operator += (const Point& p) { x += p.x, y += p.y; return *this; }
	Point& operator -= (const Point& p) { x -= p.x, y -= p.y; return *this; }
	Point& operator *= (const T& t) { x *= t, y *= t; return *this; }
	Point& operator /= (const T& t) { x /= t, y /= t; return *this; }

	friend Point operator + (const Point& a, const Point& b) { return Point(a.x+b.x, a.y+b.y); }
	friend Point operator - (const Point& a, const Point& b) { return Point(a.x-b.x, a.y-b.y); }
	friend Point operator * (const Point& a, const T& t) { return Point(a.x*t, a.y*t); }
	friend Point operator * (const T& t ,const Point& a) { return Point(t*a.x, t*a.y); }
	friend Point operator / (const Point& a, const T& t) { return Point(a.x/t, a.y/t); }

	AreaT dist2() const { return AreaT(x) * AreaT(x) + AreaT(y) * AreaT(y); }
	auto dist() const { return std::sqrt(dist2()); }
	Point unit() const { return *this / this->dist(); }
	auto angle() const { return std::atan2(y, x); }

	T int_norm() const { return std::gcd(x,y); }
	Point int_unit() const { if (!x && !y) return *this; return *this / this->int_norm(); }

	// Convenient free-functions, mostly for generic interop
	friend auto norm(const Point& a) { return a.dist2(); }
	friend auto abs(const Point& a) { return a.dist(); }
	friend auto unit(const Point& a) { return a.unit(); }
	friend auto arg(const Point& a) { return a.angle(); }
	friend auto int_norm(const Point& a) { return a.int_norm(); }
	friend auto int_unit(const Point& a) { return a.int_unit(); }

	Point perp_cw() const { return Point(y, -x); }
	Point perp_ccw() const { return Point(-y, x); }

	friend AreaT dot(const Point& a, const Point& b) { return AreaT(a.x) * AreaT(b.x) + AreaT(a.y) * AreaT(b.y); }
	friend AreaT cross(const Point& a, const Point& b) { return AreaT(a.x) * AreaT(b.y) - AreaT(a.y) * AreaT(b.x); }
	friend AreaT cross3(const Point& a, const Point& b, const Point& c) { return cross(b-a, c-a); }

	// Complex numbers and rotation
	friend Point conj(const Point& a) { return Point(a.x, -a.y); }

	// Returns conj(a) * b
	friend Point dot_cross(const Point& a, const Point& b) { return Point(dot(a, b), cross(a, b)); }
	friend Point cmul(const Point& a, const Point& b) { return dot_cross(conj(a), b); }
	friend Point cdiv(const Point& a, const Point& b) { return dot_cross(b, a) / b.dist2(); }

	// Must be a unit vector; otherwise multiplies the result by abs(u)
	Point rotate(const Point& u) const { return dot_cross(conj(u), *this); }
	Point unrotate(const Point& u) const { return dot_cross(u, *this); }

	friend bool lex_less(const Point& a, const Point& b) {
		return std::tie(a.x, a.y) < std::tie(b.x, b.y);
	}

	friend bool same_dir(const Point& a, const Point& b) { return cross(a,b) == 0 && dot(a,b) > 0; }

	// check if 180 <= s..t < 360
	friend bool is_reflex(const Point& a, const Point& b) { auto c = cross(a,b); return c ? (c < 0) : (dot(a, b) < 0); }

	// operator < (s,t) for angles in [base,base+2pi)
	friend bool angle_less_from(const Point& base, const Point& s, const Point& t) {
		int r = is_reflex(base, s) - is_reflex(base, t);
		return r ? (r < 0) : (0 < cross(s, t));
	}
	// operator < (s,t) for angles in (base,base+2pi]
	friend bool angle_less_upto(const Point& base, const Point& s, const Point& t) {
		int r = is_reflex(t, base) - is_reflex(s, base);
		return r ? (r < 0) : (0 < cross(s, t));
	}

	friend auto angle_cmp_from(const Point& base) {
		return [base](const Point& s, const Point& t) { return angle_less_from(base, s, t); };
	}
	friend auto angle_cmp_upto(const Point& base) {
		return [base](const Point& s, const Point& t) { return angle_less_upto(base, s, t); };
	}
	friend auto angle_cmp_center_from(const Point& center, const Point& dir) {
		return [center, dir](const Point& s, const Point& t) -> bool { return angle_less_from(dir, s-center, t-center); };
	}
	friend auto angle_cmp_center_upto(const Point& center, const Point& dir) {
		return [center, dir](const Point& s, const Point& t) -> bool { return angle_less_upto(dir, s-center, t-center); };
	}

	// is p in [s,t] taken ccw? 1/0/-1 for in/border/out
	friend int angle_between(const Point& s, const Point& t, const Point& p) {
		if (same_dir(p, s) || same_dir(p, t)) return 0;
		return angle_less_from(s, p, t) ? 1 : -1;
	}
};

} // namespace wala
#line 125 __BASE_FILE__
#endif // endregion

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		using pt_t = wala::Point<int, int>;
		std::vector<pt_t> P(N);
		for (auto& p : P) std::cin >> p;

		assert(N >= 3);

		std::vector<std::vector<std::array<pt_t, 2>>> halfplanes(N);

		{
			std::vector<std::array<int, 2>> evts; evts.reserve(N * (N-1));
			for (int i = 0; i < N; i++) {
				for (int j = 0; j < N; j++) {
					if (i == j) continue;
					evts.push_back({i, j});
				}
			}
			std::sort(evts.begin(), evts.end(), [&](auto a, auto b) -> bool {
				pt_t da = P[a[1]] - P[a[0]];
				pt_t db = P[b[1]] - P[b[0]];
				return angle_less_upto(pt_t{0, 1}, da, db);
			});

			std::vector<int> cur_rank(N);
			{
				std::vector<int> init_pts(N);
				std::iota(init_pts.begin(), init_pts.end(), 0);
				std::sort(init_pts.begin(), init_pts.end(), [&](int i, int j) -> bool {
					return lex_less(P[i], P[j]);
				});
				for (int i = 0; i < N; i++) { std::cerr << init_pts[i] << ' '; } std::cerr << '\n';
				for (int i = 0; i < N; i++) cur_rank[init_pts[i]] = i;
			}

			for (auto [i, j] : evts) {
				std::cerr << "swap " << i << ' ' << j << '\n';
				assert(cur_rank[i] - cur_rank[j] == 1);
				halfplanes[cur_rank[j]].push_back({P[i], P[j]});
				halfplanes[cur_rank[i]].push_back({P[i], P[j]});
				cur_rank[j]++;
				cur_rank[i]--;
			}
		}

		// We want the right-hand-side of plane[0] -> plane[1]
		auto is_nonempty = [&](std::vector<std::array<pt_t, 2>> halfplanes) -> bool {
			return true;
		};

		int ans = 0;
		while (!halfplanes[ans].empty() && is_nonempty(halfplanes[ans])) ans++;
		assert(ans >= 1);
		std::cout << ans << '\n';
	}

	return 0;
}
