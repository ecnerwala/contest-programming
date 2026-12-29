#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	int T; std::cin >> T;
	while (T--) {
		int N; std::cin >> N;
		std::vector<int> A(N); for (auto& a : A) std::cin >> a;
		std::vector<int> B(N); for (auto& b : B) std::cin >> b;

		std::vector<int> invA(N+1);
		for (int i = 0; i < N; i++) { invA[A[i]] = i; }
		std::vector<int> invB(N+1);
		for (int i = 0; i < N; i++) { invB[B[i]] = i; }

		std::vector<int> primes; primes.reserve(N);
		std::vector<int> pfac(N+1);
		std::vector<int> mu(N+1);
		mu[1] = 1;
		for (int i = 2; i <= N; i++) {
			if (!pfac[i]) {
				primes.push_back(i);
				pfac[i] = i;
				mu[i] = -1;
			}
			for (int p : primes) {
				if (int64_t(i) * int64_t(p) > N) break;
				pfac[i*p] = p;
				if (p == pfac[i]) {
					mu[i*p] = 0;
					break;
				} else {
					mu[i*p] = -mu[i];
				}
			}
		}

		std::vector<std::vector<int>> out_edges(N);
		std::vector<int> in_deg(N);
		{
			std::vector<int> lsts(N+1, -1);
			for (int i = 0; i < N; i++) {
				for (int v = A[i]; v > 1; ) {
					int p = pfac[v];
					while (v % p == 0) v /= p;
					if (lsts[p] != -1) {
						out_edges[lsts[p]].push_back(i);
						in_deg[i]++;
					}
					lsts[p] = i;
				}
			}
		}

		std::priority_queue<int, std::vector<int>, std::greater<int>> pq;
		for (int i = 0; i < N; i++) {
			if (!in_deg[i]) {
				pq.push(invB[A[i]]);
			}
		}
		
		for (int v = 1; v <= N; v++) {
			int mu = 1;
			for (int a = v; a > 1; ) {
				int p = pfac[a];
				a /= p;
				if (a % p == 0) { mu = 0; break; }
				mu = -mu;
			}
			if (!mu) continue;
		}

		while (!pq.empty()) {
			int j = pq.top(); pq.pop();
			int v = B[j];
			int a_pos = invA[v];
			for (int nxt : out_edges[a_pos]) {
				if (!--in_deg[nxt]) {
					pq.push(invB[A[nxt]]);
				}
			}

			// Check if j is actually good: we need everything in the prefix to be nonzero gcd with v
		}
	}

	return 0;
}

// Is there some permutation C so that inversions(C, A) are all gcd 1, and inversions(B, A) are all gcd > 1?
// Modulo every prime, A must stay as is, which gives some partial ordering.
// Then what? Greedy?
