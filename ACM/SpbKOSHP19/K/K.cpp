#include<bits/stdc++.h>
using namespace std;

struct node {
	node * c[2] = {nullptr, nullptr};
	node * p = nullptr;
	bool flip = false;

	inline int d() {
		assert(p);
		return p->c[1] == this;
	}

	//whether or not root
	inline bool r() {
		return !(p && p->c[d()] == this);
	}

	void update() {}

	void propogate() {
		if(flip) {
			flip = false;
			swap(c[0], c[1]);
			for(int i = 0; i < 2; i++) {
				if(c[i]) c[i]->flip = !c[i]->flip;
			}
		}
	}
	void propogate_all() {
		if (!r()) p->propogate_all();
		propogate();
	}

	void rot() {
		assert(p);
		p->propogate();
		propogate();

		int x = d();
		node *pa = p;
		node *ch = c[!x];

		if(!pa->r()) pa->p->c[pa->d()] = this;
		p = pa->p;

		pa->c[x] = ch;
		if(ch) ch->p = pa;

		c[!x] = pa;
		pa->p = this;

		pa->update();
		update();
	}

	//post-condition - propogation done
	void splay() {
		propogate_all();
		while(!r()) {
			if(!p->r()) {
				if(p->d() == d()) p->rot();
				else rot();
			}
			rot();
		}
	}

	void expose() {
		splay();
		while(p) {
			p->splay();
			p->c[1] = this;
			rot();
		}
		c[1] = NULL;
	}

	void make_root() {
		expose();
		flip = !flip;
	}

	void cut() {
		expose();
		assert(!flip);
		if(c[0]) c[0]->p = NULL;
		c[0] = NULL;
	}

	void link(node *n) {
		make_root();
		p = n;
	}

	node* getRoot() {
		if(p) return p->getRoot();
		else return this;
	}
};

const int MAXN = 3.1e5;
int N;
int A[MAXN];
unordered_map<int, int> nodes;
node n[MAXN];
int Anodes[MAXN];

bool isGood[MAXN];
int dp[MAXN];

int main() {
	ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	cin >> N;
	for (int i = 0; i < N; i++) {
		cin >> A[i];
		if (!nodes.count(A[i])) {
			nodes[A[i]] = i;
		}
		Anodes[i] = nodes[A[i]];
	}
	/*
	for(int i = 0; i < Q; i++) {
		string s; int a, b;
		cin >> s >> a >> b;
		if(s == "conn") {
			n[a].make_root();
			n[b].expose();
			n[a].splay();
			bool good = n[b].getRoot() == &(n[a]);
			cout << (good ? "YES" : "NO") << '\n';
		} else if(s == "add") {
			n[b].link(&(n[a]));
		} else {
			n[a].make_root();
			n[b].cut();
		}
	}
	*/

	//cerr << n << '\n';
	for (int z = 0; z < 2; z++) {
		int l = N-(!z);
		int r = N-(!z);
		assert((r - l) % 2 == 0);
		for (; l > 0; l -= 2) {
			while (r > l) {
				int a = Anodes[l], b = Anodes[l+1];
				//if (l % 1000 <= 1) cerr << "trying " << A[a] << ' ' << A[b] << '\n';
				n[a].make_root();
				n[b].expose();
				bool connected = n[a].getRoot() == &(n[b]);
				//cerr << "got " << connected << '\n';
				if (!connected) {
					//cerr << "linking " << A[a] << ' ' << A[b] << '\n';
					n[b].link(&(n[a]));
					break;
				} else {
					r -= 2;
					if (r > l) {
						a = Anodes[r], b = Anodes[r+1];
						//cerr << "cutting " << A[a] << ' ' << A[b] << '\n';
						n[a].make_root();
						n[b].cut();
					}
				}
			}
			if (r - l >= (A[l-1] * 2)) {
				// mark as good
				//cerr << l-1 << ' ' << l + A[l-1]*2 << '\n';
				isGood[l-1] = true;
			}
		}
		while (r > l) {
			r -= 2;
			if (r > l) {
				int a = Anodes[r], b = Anodes[r+1];
				//cerr << "cutting " << A[a] << ' ' << A[b] << '\n';
				n[a].make_root();
				//cerr << "made root" << '\n';
				n[b].cut();
				//cerr << "cut" << '\n';
			}
		}
	}

	long long ans = 0;
	for (int i = N-1; i >= 0; i--) {
		if (isGood[i]) {
			//cerr << i << ' ' << i+1+A[i]*2 << '\n';
			dp[i] = 1;
			dp[i] += dp[i + 1 + A[i] * 2];
			ans += dp[i];
		}
	}
	cout << ans << '\n';

	return 0;
}
