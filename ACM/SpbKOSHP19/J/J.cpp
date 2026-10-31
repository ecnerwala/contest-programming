#include<bits/stdc++.h>
using namespace std;

template <int MOD_> struct modnum {
	static constexpr int MOD = MOD_;
	static_assert(MOD_ > 0, "MOD must be positive");

private:
	using ll = long long;

	int v;

	static int minv(int a, int m) {
		a %= m;
		assert(a);
		return a == 1 ? 1 : int(m - ll(minv(m, a)) * ll(m) / a);
	}

public:

	modnum() : v(0) {}
	modnum(ll v_) : v(int(v_ % MOD)) { if (v < 0) v += MOD; }
	explicit operator int() const { return v; }
	friend std::ostream& operator << (std::ostream& out, const modnum& n) { return out << int(n); }
	friend std::istream& operator >> (std::istream& in, modnum& n) { ll v_; in >> v_; n = modnum(v_); return in; }

	friend bool operator == (const modnum& a, const modnum& b) { return a.v == b.v; }
	friend bool operator != (const modnum& a, const modnum& b) { return a.v != b.v; }

	modnum inv() const {
		modnum res;
		res.v = minv(v, MOD);
		return res;
	}
	friend modnum inv(const modnum& m) { return m.inv(); }
	modnum neg() const {
		modnum res;
		res.v = v ? MOD-v : 0;
		return res;
	}
	friend modnum neg(const modnum& m) { return m.neg(); }

	modnum operator- () const {
		return neg();
	}
	modnum operator+ () const {
		return modnum(*this);
	}

	modnum& operator ++ () {
		v ++;
		if (v == MOD) v = 0;
		return *this;
	}
	modnum& operator -- () {
		if (v == 0) v = MOD;
		v --;
		return *this;
	}
	modnum& operator += (const modnum& o) {
		v += o.v;
		if (v >= MOD) v -= MOD;
		return *this;
	}
	modnum& operator -= (const modnum& o) {
		v -= o.v;
		if (v < 0) v += MOD;
		return *this;
	}
	modnum& operator *= (const modnum& o) {
		v = int(ll(v) * ll(o.v) % MOD);
		return *this;
	}
	modnum& operator /= (const modnum& o) {
		return *this *= o.inv();
	}

	friend modnum operator ++ (modnum& a, int) { modnum r = a; ++a; return r; }
	friend modnum operator -- (modnum& a, int) { modnum r = a; --a; return r; }
	friend modnum operator + (const modnum& a, const modnum& b) { return modnum(a) += b; }
	friend modnum operator - (const modnum& a, const modnum& b) { return modnum(a) -= b; }
	friend modnum operator * (const modnum& a, const modnum& b) { return modnum(a) *= b; }
	friend modnum operator / (const modnum& a, const modnum& b) { return modnum(a) /= b; }
};
using num = modnum<int(1e9)+7>;

const int S = 1 << 19;
int seg[2*S];

const int MAXN = 3.1e5;
int N;
int A[MAXN];
int invA[MAXN];

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> N;
	for (int i = 0; i < N; i++) {
		cin >> A[i];
		invA[A[i]] = i;
	}
	for (int i = 0; i < N; i++) {
		seg[S+i] = 1;
	}
	for (int i = S-1; i > 0; i--) seg[i] = seg[2*i] + seg[2*i+1];

	auto getRange = [](int l, int r) {
		int ans = 0;
		for (int a = S+l, b = S+r; a < b; a /= 2, b /= 2) {
			if (a & 1) ans += seg[a++];
			if (b & 1) ans += seg[--b];
		}
		return ans;
	};

	invA[N+1] = N;

	vector<int> cnts(N+1);
	for (int i = N; i > 0; i--) {
		int x = invA[i], y = invA[i+1];

		for (int a = S+x; a > 0; a /= 2) seg[a] --;

		// from x to y
		int cnt = 0;
		if (x < y) {
			cnt = getRange(x, y);
		} else {
			cnt = getRange(x, N) + getRange(0, y);
		}
		//cerr << cnt << '\n';
		cnts[i] = cnt;
	}

	num ind = 0;
	num pnum = 0;
	assert(cnts[1] == 0);
	for (int i = 2; i <= N; i++){
		ind += pnum * num(i);
		ind += num(cnts[i]);
		pnum *= num(i); pnum += num(cnts[i]);
	}
	cout << ind+1 << '\n';

	return 0;
}
