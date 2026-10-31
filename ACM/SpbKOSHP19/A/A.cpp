#include<bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	ll a,b,c; cin >> a >> b >> c;
	ll z = max(a,max(b,c));
	ll x = min(a,min(b,c));
	ll y = a^b^c^x^z;

	ll d1 = z - x;
	ll d2 = z - y;

	assert(d1 >= d2);

	ll v = d1 - d2;
	d1 += v, d2 += v;
	if ((d1 + d2 + v) % 2) {
		d1++, d2++, v++;
	}
	cout << (d1 + d2 + v) / 2 << '\n';

	return 0;
}
