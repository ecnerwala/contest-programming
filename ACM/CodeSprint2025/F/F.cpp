#include <bits/stdc++.h>

struct splay_node {
	splay_node* p = nullptr;
	std::array<splay_node*, 2> c = {nullptr, nullptr};
	bool lazy_flip = false;
	bool dir = false;
	bool is_cyc = false;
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

		assert(!is_cyc);
		if (pa->p) {
			assert(!pa->is_cyc);
			pa->p->c[pa->d()] = this;
		} else {
			is_cyc = pa->is_cyc;
			pa->is_cyc = false;
		}
		this->p = pa->p;

		if (ch) ch->p = pa;
		pa->c[x] = ch;

		pa->p = this;
		this->c[!x] = pa;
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

	std::vector<std::array<splay_node, 4>> monkey_nodes(N);
	std::vector<std::array<int, 2>> monkey_locs(N);
	std::vector<std::array<splay_node, 2>> mirror_nodes(M+Q);
	int nxt_mirror_node = 0;

	auto dbg = [&](splay_node* it) -> std::string {
		splay_node* mon = monkey_nodes.data()->data();
		splay_node* mir = mirror_nodes.data()->data();
		if (mon <= it && it < (mon + 4 * N)) {
			return std::format("monkey_{}_{}", int(it-mon) / 4 + 1, "SNWE"[int(it-mon) % 4]);
		} else if (mir <= it && it < (mir + 2 * (nxt_mirror_node))) {
			return std::format("mirror_{}_{}", int(it-mir) / 2, int(it-mir)%2);
		} else assert(false);
	};
	auto dbg2 = [&](std::pair<splay_node*, bool> v) -> std::string {
		return dbg(v.first) + "+-"[v.second];
	};
	auto dump_tree = [&](splay_node* rt) -> void {
		auto dump_tree_rec = [&](auto&& self, splay_node* x) -> void {
			if (!x) return;
			x->downdate();
			self(self, x->c[0]);
			cerr << dbg(x) << "+-"[x->dir] << ' ';
			self(self, x->c[1]);
		};
		assert(!rt->p);
		dump_tree_rec(dump_tree_rec, rt);
		if (rt->is_cyc) cerr << "cyc" << ' ';
		cerr << '\n';
	};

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

	auto cut_right = [&](splay_node* a) -> splay_node* {
		assert(!a->lazy_flip);
		auto r = a->c[1];
		a->c[1] = nullptr;
		if (r) r->p = nullptr;
		return r;
	};

	auto split = [&](std::pair<splay_node*, bool> l, std::pair<splay_node*, bool> r) -> void {
		cerr << "split " << dbg2(l) << ' ' << dbg2(r) << '\n';
		auto it = get_line(l);
		assert(!it->p);
		//dump_tree(it);
		if (it->is_cyc) {
			it->is_cyc = false;
			auto v = cut_right(it);
			if (v) {
				v = get_rightmost(v);
				assert(!it->p);
				assert(!v->c[1]);
				assert(it != v);
				assert(!v->is_cyc);
				assert(!v->lazy_flip);
				v->c[1] = it;
				it->p = v;
			}
		} else {
			assert(!it->lazy_flip);
			assert(it->c[1]);
			it->c[1]->p = nullptr;
			it->c[1] = nullptr;
		}
	};
	auto merge = [&](std::pair<splay_node*, bool> l, std::pair<splay_node*, bool> r) -> void {
		cerr << "merge " << dbg2(l) << ' ' << dbg2(r) << '\n';
		auto it = get_line(l);
		assert(!it->p);
		assert(!it->is_cyc);
		auto jt = get_line(r);
		assert(!jt->p);
		assert(!jt->is_cyc);
		assert(it != jt);
		if (it->p) {
			// then we must be joining the two ends of the same cycle
			jt->is_cyc = true;
		} else {
			assert(!it->c[1]);
			assert(!jt->c[1]);
			jt->do_flip();
			it->c[1] = jt;
			jt->p = it;
		}
		//dump_tree(it);
	};


	auto remove_node = [&](std::array<int, 2> loc) -> std::array<std::array<std::pair<splay_node*, bool>, 2>, 2> {
		std::array<std::array<std::pair<splay_node*, bool>, 2>, 2> ps;
		for (int z = 0; z < 2; z++) {
			auto it = lines[z][loc[z]].find(loc[!z]);
			assert(it != lines[z][loc[z]].end());
			ps[z] = it->second;
			if (it != lines[z][loc[z]].begin()) {
				split(std::prev(it)->second[1], it->second[0]);
			}
			if (std::next(it) != lines[z][loc[z]].end()) {
				split(it->second[1], std::next(it)->second[0]);
			}
			if (it != lines[z][loc[z]].begin() && std::next(it) != lines[z][loc[z]].end()) {
				merge(std::prev(it)->second[1], std::next(it)->second[0]);
			}
			lines[z][loc[z]].erase(it);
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
				assert(!ps[z][v].first->is_cyc);
			}
		}
	};

	auto insert_node = [&](std::array<int, 2> loc, std::array<std::array<std::pair<splay_node*, bool>, 2>, 2> ps) {
		for (int z = 0; z < 2; z++) {
			auto [it, did_insert] = lines[z][loc[z]].insert({loc[!z], ps[z]});
			assert(did_insert);

			if (it != lines[z][loc[z]].begin() && std::next(it) != lines[z][loc[z]].end()) {
				split(std::prev(it)->second[1], std::next(it)->second[0]);
			}
			if (it != lines[z][loc[z]].begin()) {
				merge(std::prev(it)->second[1], it->second[0]);
			}
			if (std::next(it) != lines[z][loc[z]].end()) {
				merge(it->second[1], std::next(it)->second[0]);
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
		cerr << "query " << dbg(it) << '\n';
		assert(!it->p);
		assert(!it->is_cyc);
		assert(!it->c[0]);
		//dump_tree(it);
		if (!it->c[1]) {
			return -1;
		} else {
			it = get_rightmost(it);
			cerr << "got " << dbg(it) << '\n';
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
