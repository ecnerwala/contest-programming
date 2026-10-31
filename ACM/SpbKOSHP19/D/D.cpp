#include<bits/stdc++.h>
using namespace std;

const int MAXN = 16;
int N;
int A[MAXN];
int sum[1<<MAXN];

int zeroMatch[1<<MAXN];
int anyMatch[1<<MAXN];
int garbageMatch[1<<MAXN];

int dp[1<<MAXN];
int prv[1<<MAXN];
vector<pair<int, int>> cuts[1<<MAXN];

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> N;
	for (int i = 0; i < N; i++) {
		cin >> A[i];
	}
	sum[0] = 0;
	for (int i = 0; i < N; i++) {
		for (int m = 0; m < (1 << i); m++) {
			sum[(1<<i) | m] = sum[m] + A[i];
		}
	}

	int garbage = 360 - sum[(1<<N)-1];

	for (int a = 0; a < (1 << N); a++) {
		int rem = (1<<N)-1-a;
		for (int b = rem; b > 0; b = (b-1) & rem) {
			assert(b);
			if (sum[a] == sum[b]) {
				zeroMatch[a|b] = b;
			}
			if (abs(sum[a] - sum[b]) == garbage) {
				garbageMatch[a|b] = b;
			}
			if (abs(sum[a] - sum[b]) <= garbage) {
				anyMatch[a|b] = b;
			}
		}
	}

	dp[0] = 0;
	cuts[0].push_back({0, 1});

	for (int m = 1; m < (1 << N); m++) {
		dp[m] = -(2*N+2);
		for (int a = m; a > 0; a = (a-1) & m) {
			if (zeroMatch[a] && dp[m^a] >= 0) {
				if (dp[m^a] + 1 >= dp[m]) {
					dp[m] = dp[m^a] + 1;
					prv[m] = a;
				}
			}
		}
		if (prv[m]) {
			int a = prv[m];
			cuts[m] = cuts[m^a];
			int x = zeroMatch[a];
			int s = sum[m] / 2;
			int vx = sum[m^a] / 2;
			int vy = sum[m^a] / 2;
			for (int i = 0; i < N; i++) {
				if (x & (1 << i)) {
					vx += A[i];
					if (vx == s) { continue; }
					cuts[m].push_back({vx, 0});
				} else if (a & (1 << i)) {
					vy += A[i];
					if (vy == s) { continue; }
					cuts[m].push_back({180 + vy, 0});
				}
			}
			if (s == 180) {
				assert(m == ((1 << N)-1));
				assert(garbage == 0);
			} else {
				cuts[m].push_back({s, 1});
			}
		}
	}

	int res = N + (garbage > 0);
	vector<pair<int, int>> ans;
	ans.push_back({0,0});
	for (int i = 0, v = 0; i < N; i++) {
		v += A[i];
		if (v != 360) ans.push_back({v, 0});
	}

	assert(res == int(ans.size()));

	if (dp[(1<<N)-1] >= 0) {
		int cnd = N - dp[(1<<N)-1] + (garbage > 0);
		//cerr << "full cnd" << cnd << '\n';
		if (cnd < res) {
			//cerr << "using full cnd" << '\n';
			res = cnd;
			ans = cuts[(1<<N)-1];
			assert(res == int(ans.size()));
		}
	}

	if (garbage > 0) {
		for (int m = 0; m < (1 << N) - 1; m++) {
			if (dp[m] < 0) continue;
			int a = (1 << N) - 1 - m;
			assert(a);
			if (garbageMatch[a]) {
				int cnd = N - dp[m] + 0;
				if (cnd < res) {
					res = cnd;
					ans = cuts[m];
					int x = garbageMatch[a];
					int vx = sum[m] / 2;
					int vy = sum[m] / 2;
					for (int i = 0; i < N; i++) {
						if (x & (1 << i)) {
							vx += A[i];
							if (vx == 180) { continue; }
							ans.push_back({vx, 0});
						} else if (a & (1 << i)) {
							vy += A[i];
							if (vy == 180) { continue; }
							ans.push_back({180 + vy, 0});
						}
					}
					assert(res == int(ans.size()));
				}
			} else if (anyMatch[a]) {
				int cnd = N - dp[m] + 1;
				if (cnd < res) {
					res = cnd;
					ans = cuts[m];
					int x = anyMatch[a];
					assert(x);
					int vx = sum[m] / 2;
					int vy = sum[m] / 2;
					for (int i = 0; i < N; i++) {
						if (x & (1 << i)) {
							vx += A[i];
							if (vx == 180) { continue; }
							ans.push_back({vx, 0});
						} else if (a & (1 << i)) {
							vy += A[i];
							if (vy == 180) { continue; }
							ans.push_back({180 + vy, 0});
						}
					}
					assert(res == int(ans.size()));
				}
			}
		}
	}
	cout << ans.size() << '\n';
	for (auto it : ans) {
		cout << it.first << ' ' << it.second << '\n';
	}
	/*
	cerr << res << '\n';
	cerr << ans.size() << '\n';
	for (auto it : ans) {
		cerr << it.first << ' ' << it.second << '\n';
	}
	*/
	assert(res == int(ans.size()));

	return 0;
}
