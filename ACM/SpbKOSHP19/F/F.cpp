#include<bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	ll X[3]; cin >> X[0] >> X[1] >> X[2];
	ll A[3]; cin >> A[0] >> A[1] >> A[2];

	ll T[3]; cin >> T[0] >> T[1] >> T[2];
	ll D; cin >> D;

	ll k, i, l, j; cin >> k >> i >> l >> j; k--, l--;
	assert(i != A[k] && i != A[k]+1);
	assert(j != A[l] && j != A[l]+1);

	ll dist[6][6];
	for (int x = 0; x < 6; x++) {
		for (int y = 0; y < 6; y++) {
			dist[x][y] = (x == y) ? 0 : ll(1e18);
		}
	}
	for (int a = 0; a < 3; a++) {
		dist[2*a+1][2*a] = dist[2*a][2*a+1] = T[a];
	}
	dist[0][3] = dist[3][0] = D;
	dist[2][5] = dist[5][2] = D;
	dist[4][1] = dist[1][4] = D;
	for (int z = 0; z < 6; z++) {
		for (int x = 0; x < 6; x++) {
			for (int y = 0; y < 6; y++) {
				dist[x][y] = min(dist[x][y], dist[x][z] + dist[z][y]);
			}
		}
	}

	if (k == l) {
		ll ans = abs(i-j) * T[k];
		if ((i < A[k]) != (j < A[l])) {
			ll detour = (D + D + D + T[0] + T[1] + T[2] - T[k]);
			ans += min(detour - T[k], 0ll);
		}
		cout << ans << '\n';
	} else {
		ll toTri = 0;
		if (i > A[k]) {
			toTri += T[k] * (i - (A[k]+1));
		} else {
			toTri += T[k] * (A[k] - i);
		}

		if (j > A[l]) {
			toTri += T[l] * (j - (A[l]+1));
		} else {
			toTri += T[l] * (A[l] - j);
		}
		
		cout << toTri + dist[2*k + (i > A[k])][2*l + (j > A[l])] << '\n';
	}

	return 0;
}
