#include <bits/stdc++.h>

struct splay_node {
	splay_node* p = nullptr;
	std::array<splay_node*, 2> c = {nullptr, nullptr};
	bool lazy_flip = false;
	bool dir = false;
	int d() const {
		assert(p);
		return this == p->c[1];
	}
	void do_flip() {
		dir ^= 1;
		std::swap(c[0], c[1]);
		lazy_flip ^= 1;
	}
	void downdate() {
		if (lazy_flip) {
			if (c[0]) c[0]->do_flip();
			if (c[1]) c[1]->do_flip();
			lazy_flip = false;
		}
	}

	void downdate_all() {
		if (p) p->downdate_all();
		downdate();
	}

	void rot() {
		int x = d();
		splay_node* pa = p;
		splay_node* ch = c[!x];

		assert(pa);
		assert(!lazy_flip);
		assert(!pa->lazy_flip);

		if (pa->p) pa->p->c[pa->d()] = this;
		this->p = pa->p;

		if (ch) ch->p = pa;
		pa->c[x] = ch;

		pa->p = this;
		this->c[!x] = p;
	}

	void splay() {
		while (p) {
			if (p->p) {
				if (p->d() == d()) p->rot();
				else rot();
			}
			rot();
		}
	}
};

int main() {
	using namespace std;
	ios_base::sync_with_stdio(false), cin.tie(nullptr);

	int N, M, Q; cin >> N >> M >> Q;

	const int X_MAX = int(1e6)+1;
	const int X_MOD = int(1e6)+3;

	std::array<std::vector<std::map<int, std::array<std::pair<splay_node*, bool>, 2>>>, 2> lines;
	lines[0].resize(X_MAX);
	lines[1].resize(X_MAX);

	auto get_line = [&](std::pair<splay_node*, bool> a) -> splay_node* {
		assert(a.first);
		a.first->downdate_all();
		a.first->splay();
		if (a.first->dir != a.second) {
			a.first->do_flip();
			a.first->downdate();
		}
		assert(a.first->dir == a.second);
		assert(!a.first->p);
		assert(!a.first->lazy_flip);
		return a.first;
	};

	std::vector<std::array<splay_node, 4>> monkey_nodes(N);
	std::vector<std::array<int, 2>> monkey_locs(N);

	auto cut_right = [&](splay_node* a) -> splay_node* {
		assert(!a->lazy_flip);
		auto r = a->c[1];
		a->c[1] = nullptr;
		if (r) r->p = nullptr;
		return r;
	};

	auto get_rightmost = [&](splay_node* a) -> splay_node* {
		assert(!a->p);
		while (true) {
			a->downdate();
			if (a->c[1]) {
				a = a->c[1];
			} else {
				break;
			}
		}
		a->splay();
		assert(!a->lazy_flip);
		assert(!a->p);
		assert(!a->c[1]);
		return a;
	};

	auto remove_node = [&](std::array<int, 2> loc) -> std::array<std::array<std::pair<splay_node*, bool>, 2>, 2> {
		std::array<std::array<std::pair<splay_node*, bool>, 2>, 2> ps;
		for (int z = 0; z < 2; z++) {
			auto it = lines[z][loc[z]].find(loc[!z]);
			assert(it != lines[z][loc[z]].end());
			ps[z] = it->second;
			lines[z][loc[z]].erase(it);
			auto r0 = cut_right(get_line(ps[z][0]));
			auto r1 = cut_right(get_line(ps[z][1]));
			if (r0 && r1) {
				// meld
				r0->do_flip();
				r0 = get_rightmost(r0);

				r0->c[1] = r1;
				r1->p = r0;
			}
		}
		return ps;
	};

	auto remove_monkey = [&](int i) -> void {
		auto ps = remove_node(monkey_locs[i]);
		for (int z = 0; z < 2; z++) {
			for (int v = 0; v < 2; v++) {
				assert(ps[z][v].first == &monkey_nodes[i][2*z+v]);
				assert(ps[z][v].second == false);
				assert(!ps[z][v].first->p);
				assert(!ps[z][v].first->c[0]);
				assert(!ps[z][v].first->c[1]);
			}
		}
	};

	auto insert_node = [&](std::array<int, 2> loc, std::array<std::array<std::pair<splay_node*, bool>, 2>, 2> ps) {
		for (int z = 0; z < 2; z++) {
			auto [it, did_insert] = lines[z][loc[z]].insert({loc[!z], ps[z]});
			assert(did_insert);

			if (it != lines[z][loc[z]].begin()) {
				auto o = std::prev(it)->second[1];
				auto v = get_line(o);
				assert(v);
				cut_right(v);
				v->do_flip();
				auto x = get_line(ps[z][0]);
				assert(!x->c[1]);
				assert(!v->p);
				x->c[1] = v;
				v->p = x;
			}
			if (std::next(it) != lines[z][loc[z]].end()) {
				auto o = std::next(it)->second[0];
				auto v = get_line(o);
				assert(v);
				// we already cut the right side
				assert(!v->c[1]);
				v->do_flip();
				auto x = get_line(ps[z][1]);
				assert(!x->c[1]);
				assert(!v->p);
				x->c[1] = v;
				v->p = x;
			}
		}
	};

	auto insert_monkey = [&](int i) -> void {
		auto loc = monkey_locs[i];
		for (int z = 0; z < 4; z++) {
			assert(!monkey_nodes[i][z].p);
			assert(!monkey_nodes[i][z].c[0]);
			assert(!monkey_nodes[i][z].c[1]);
		}

		insert_node(loc, {
			std::array<std::pair<splay_node*, bool>, 2>{
				std::pair<splay_node*, bool>{&monkey_nodes[i][0], false},
				std::pair<splay_node*, bool>{&monkey_nodes[i][1], false}
			},
			std::array<std::pair<splay_node*, bool>, 2>{
				std::pair<splay_node*, bool>{&monkey_nodes[i][2], false},
				std::pair<splay_node*, bool>{&monkey_nodes[i][3], false}
			}
		});
	};

	std::vector<std::array<splay_node, 2>> mirror_nodes(M+Q);
	int nxt_mirror_node = 0;
	auto remove_mirror = [&](int x, int y) -> void {
		auto ps = remove_node({x, y});
		for (int z = 0; z < 2; z++) {
			for (int v = 0; v < 2; v++) {
				assert(ps[z][v].second == z);
				assert(!ps[z][v].first->p);
				assert(!ps[z][v].first->c[0]);
				assert(!ps[z][v].first->c[1]);
			}
		}
		assert(
			(ps[0][0].first == ps[1][0].first && ps[0][1].first == ps[1][1].first)
			|| (ps[0][0].first == ps[1][1].first && ps[0][1].first == ps[1][0].first)
		);
	};
	auto maybe_remove_mirror = [&](int x, int y) -> void {
		auto itx = lines[0][x].find(y);
		if (itx != lines[0][x].end()) remove_mirror(x, y);
	};
	auto set_mirror = [&](int x, int y, char c) -> void {
		cerr << "set " << x << ' ' << y << ' ' << c << '\n';
		auto& nodes = mirror_nodes[nxt_mirror_node++];
		if (c == '\\') {
			insert_node({x, y}, {
				std::array<std::pair<splay_node*, bool>, 2>{
					std::pair<splay_node*, bool>{&nodes[0], false},
					std::pair<splay_node*, bool>{&nodes[1], false}
				},
				std::array<std::pair<splay_node*, bool>, 2>{
					std::pair<splay_node*, bool>{&nodes[0], true},
					std::pair<splay_node*, bool>{&nodes[1], true}
				}
			});
		} else if (c == '/') {
			insert_node({x, y}, {
				std::array<std::pair<splay_node*, bool>, 2>{
					std::pair<splay_node*, bool>{&nodes[0], false},
					std::pair<splay_node*, bool>{&nodes[1], false}
				},
				std::array<std::pair<splay_node*, bool>, 2>{
					std::pair<splay_node*, bool>{&nodes[1], true},
					std::pair<splay_node*, bool>{&nodes[0], true}
				}
			});
		} else assert(false);
	};

	auto query = [&](int i, char d) -> int {
		int idx = 0;
		if (d == 'S') idx = 0;
		else if (d == 'N') idx = 1;
		else if (d == 'W') idx = 2;
		else if (d == 'E') idx = 3;
		else assert(false);
		auto it = get_line({&monkey_nodes[i][idx], false});
		assert(!it->c[0]);
		if (!it->c[1]) {
			return -1;
		} else {
			it = get_rightmost(it);
			splay_node* st = monkey_nodes.data()->data();
			if (st <= it && it < (st + 4 * N)) {
				return int(it - st) / 4 + 1;
			} else {
				return -1;
			}
		}
	};

	for (int i = 0; i < N; i++) {
		cin >> monkey_locs[i][0] >> monkey_locs[i][1];
		insert_monkey(i);
	}
	for (int j = 0; j < M; j++) {
		int x, y; char c; cin >> x >> y >> c;
		set_mirror(x, y, c);
	}
	cerr << "done inserting mirrors" << '\n';
	int ENCRYPT_S = 0;
	for (int q = 0; q < Q; q++) {
		int op; cin >> op;
		if (op == 1) {
			int i, x, y; cin >> i >> x >> y; i--;
			x += ENCRYPT_S; x %= X_MOD;
			y += ENCRYPT_S; y %= X_MOD;
			assert(0 <= x && x < X_MAX);
			assert(0 <= y && y < X_MAX);
			remove_monkey(i);
			monkey_locs[i] = {x, y};
			insert_monkey(i);
		} else if (op == 2) {
			int x, y; char c; cin >> x >> y >> c;
			x += ENCRYPT_S; x %= X_MOD;
			y += ENCRYPT_S; y %= X_MOD;
			assert(0 <= x && x < X_MAX);
			assert(0 <= y && y < X_MAX);
			if (c == '.') {
				remove_mirror(x, y);
			} else if (c == '/' || c == '\\') {
				maybe_remove_mirror(x, y);
				set_mirror(x, y, c);
			}
		} else if (op == 3) {
			int i; char d; cin >> i >> d; i--;
			int ans = query(i, d);
			cout << ans << '\n';
			ENCRYPT_S += ans;
			ENCRYPT_S += X_MOD;
			ENCRYPT_S %= X_MOD;
		}
	}

	return 0;
}
