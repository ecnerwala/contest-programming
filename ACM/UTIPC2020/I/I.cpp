#include<bits/stdc++.h>
using namespace std;

int main() {
	ios_base::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);

	int N; cin >> N;
	vector<int> F(N);
	vector<int> G(N);
	map<int, set<int>> fmap;
	for (int i = 0; i < N; i++) {
		cin >> F[i];
		fmap[F[i]].insert(i);
	}
	map<int, set<int>> gmap;
	for (int i = 0; i < N; i++) {
		cin >> G[i];
		gmap[G[i]].insert(i);
	}

	set<int> fsmall, fbig;
	for (const auto& it : fmap) {
		if (it.second.size() <= 1) {
			fsmall.insert(it.first);
		} else {
			fbig.insert(it.first);
		}
	}
	set<int> gsmall, gbig;
	for (const auto& it : gmap) {
		if (it.second.size() <= 1) {
			gsmall.insert(it.first);
		} else {
			gbig.insert(it.first);
		}
	}

	set<int> alive;
	for (int i = 0; i < N; i++) {
		alive.insert(i);
	}

	int Q; cin >> Q;
	for (int q = 0; q < Q; q++) {
		string s; cin >> s;

		assert(s == "YES" || s == "NO");
		set<int>& fToClear = (s == "YES" ? fbig : fsmall);
		for (int f : fToClear) {
			for (int i : fmap[f]) {
				assert(alive.count(i));
				alive.erase(i);
				gmap[G[i]].erase(i);
				if (gmap[G[i]].size() == 1) {
					gbig.erase(G[i]);
					gsmall.insert(G[i]);
				}
			}
			fmap.erase(f);
		}
		fToClear.clear();

		swap(F, G);
		swap(fmap, gmap);
		swap(fbig, gbig);
		swap(fsmall, gsmall);
	}

	if (alive.empty()) {
		cout << -1 << '\n';
	} else {
		for (int i : alive) {
			cout << i+1 << ' ';
		}
		cout << '\n';
	}

	return 0;
}
