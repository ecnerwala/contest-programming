#include <bits/stdc++.h>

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
	friend bool angle_less(const Point& base, const Point& s, const Point& t) {
		int r = is_reflex(base, s) - is_reflex(base, t);
		return r ? (r < 0) : (0 < cross(s, t));
	}

	friend auto angle_cmp(const Point& base) {
		return [base](const Point& s, const Point& t) { return angle_less(base, s, t); };
	}
	friend auto angle_cmp_center(const Point& center, const Point& dir) {
		return [center, dir](const Point& s, const Point& t) -> bool { return angle_less(dir, s-center, t-center); };
	}

	// is p in [s,t] taken ccw? 1/0/-1 for in/border/out
	friend int angle_between(const Point& s, const Point& t, const Point& p) {
		if (same_dir(p, s) || same_dir(p, t)) return 0;
		return angle_less(s, p, t) ? 1 : -1;
	}
};

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	using pt_t = Point<int, int64_t>;
	pt_t v_en, v_st; std::cin >> v_en >> v_st;
	int N; std::cin >> N;
	std::vector<std::array<pt_t, 2>> pts(N+2);
	pts[0] = {v_st, v_st};
	pts[N+1] = {v_en, v_en};
	for (int i = 1; i <= N; i++) {
		int l, r, y; std::cin >> l >> r >> y;
		pts[i][0] = {l, y};
		pts[i][1] = {r, y};
	}
	std::sort(pts.begin() + 1, pts.end() - 1, [&](auto a, auto b) -> bool {
		return a[0].y < b[0].y;
	});

	struct hull_t {
		pt_t p;
		double v;
	};
	std::vector<hull_t> hull_lo;
	std::vector<hull_t> hull_hi;
	int st_lo = 0, st_hi = 0;
	hull_lo.push_back({v_st, 0});
	hull_hi.push_back({v_st, 0});

	for (int i = 1; i <= N+1; i++) {
		// we want to find the distance to each guy
		auto [cur_lo, cur_hi] = pts[i];

		// prune out top guys
		while (st_lo + 1 < int(hull_lo.size()) && cross3(hull_lo.end()[-2].p, hull_lo.end()[-1].p, cur_lo) <= 0) hull_lo.pop_back();
		while (st_hi + 1 < int(hull_hi.size()) && cross3(hull_hi.end()[-2].p, hull_hi.end()[-1].p, cur_hi) >= 0) hull_hi.pop_back();

		// first, prune out old guys which are no longer visible
		while (st_lo + 1 < int(hull_lo.size()) && cross3(hull_lo[st_lo].p, hull_lo[st_lo+1].p, cur_hi) >= 0) {
			assert(st_hi + 1 == int(hull_hi.size()));
			st_lo++;
			hull_hi[st_hi] = hull_lo[st_lo];
		}
		while (st_hi + 1 < int(hull_hi.size()) && cross3(hull_hi[st_hi].p, hull_hi[st_hi+1].p, cur_lo) <= 0) {
			assert(st_lo + 1 == int(hull_lo.size()));
			st_hi++;
			hull_lo[st_lo] = hull_hi[st_hi];
		}

		double d_lo = abs(cur_lo - hull_lo.back().p) + hull_lo.back().v;
		double d_hi = abs(cur_hi - hull_hi.back().p) + hull_hi.back().v;
		hull_lo.push_back({cur_lo, d_lo});
		hull_hi.push_back({cur_hi, d_hi});
	}

	std::cout << std::fixed << std::setprecision(20) << hull_lo.back().v << '\n';

	return 0;
}
