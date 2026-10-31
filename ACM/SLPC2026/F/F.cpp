#include <bits/stdc++.h>
using namespace std;

int main(){
	ios_base::sync_with_stdio(false), cin.tie(nullptr);
	int N;
	cin >> N;
	int K;
	cin >> K;
	vector<vector<int> > row(N);
	vector<vector<int> > col(N);
	vector<vector<int> > diag1(2*N-1);
	vector<vector<int> > diag2(2*N-1);
	if(N*N < (1 << K)){
		cout << "IMPOSSIBLE" << '\n';
		exit(0);
	}
	auto add = [&](int t, int a, int color){
		if(t == 0) row[a].push_back(color);
		if(t == 1) col[a].push_back(color);
		if(t == 2) diag1[a].push_back(color);
		if(t == 3) diag2[a].push_back(color);
	};
	if(K == 1){
		add(0, 0, 0);
	} else if(K == 2){
		add(0, 0, 0);
		add(1, 0, 1);
	} else if(K == 3){
		add(0, 0, 0);
		add(3, 4, 0);
		add(1, 0, 1);
		add(3, 4, 1);
		add(3, 1, 2);
		add(3, 3, 2);
		add(3, 4, 2);
	} else if(K == 4){
		add(0, 0, 0);
		add(0, 1, 0);
		add(0, 0, 1);
		add(0, 2, 1);
		add(1, 0, 2);
		add(1, 1, 2);
		add(1, 0, 3);
		add(1, 2, 3);
	} else if(K == 5){
		add(0, 0, 0);
		add(0, 1, 0);
		add(0, 0, 1);
		add(0, 3, 1);
		add(0, 4, 1);
		add(1, 0, 2);
		add(1, 1, 2);
		add(1, 0, 3);
		add(1, 2, 3);
		add(1, 4, 3);

		add(0, 4, 4);
		add(0, 5, 4);
		add(1, 4, 4);
		add(1, 5, 4);

		// add(3, 9, 4);
		// add(3, 10, 4);
		// add(3, 11, 4);
		add(3, 8, 0);
		add(3, 8, 2);
		add(3, 9, 0);
		add(3, 9, 2);
		add(3, 10, 0);
		add(3, 10, 1);
		add(3, 10, 2);
		add(3, 10, 3);
	} else if(K == 6){
		add(0, 0, 0);
		add(0, 1, 0);
		add(0, 2, 0);
		add(0, 3, 0);
		add(0, 0, 1);
		add(0, 1, 1);
		add(0, 4, 1);
		add(0, 5, 1);
		add(0, 0, 2);
		add(0, 2, 2);
		add(0, 4, 2);
		add(0, 6, 2);

		add(1, 0, 3);
		add(1, 1, 3);
		add(1, 2, 3);
		add(1, 3, 3);
		add(1, 0, 4);
		add(1, 1, 4);
		add(1, 4, 4);
		add(1, 5, 4);
		add(1, 0, 5);
		add(1, 2, 5);
		add(1, 4, 5);
		add(1, 6, 5);
	} else if(K == 7){
		for(int i = 8; i < 12; i++) add(0, i, 6);
		for(int i = 8; i < 12; i++) add(1, i, 6);
		for(int i = 0; i < 12; i++){
			int r = i;
			if(i == 11) r = 9;
			if(i == 9) r = 11;
			if(i == 1) r = 3;
			if(i == 3) r = 1;
			for(int b = 0; b < 3; b++){
				if((r >> b) & 1){
					add(0, i, b);
				}
			}
		}
		for(int i = 0; i < 8; i++){
			for(int b = 0; b < 3; b++){
				if((i >> b) & 1){
					add(1, i, b+3);
				}
			}
		}
		for(int i = 8; i < 12; i++){
			add(1, i, 2);
		}
		add(1, 8, 3);
		add(1, 8, 4);
		add(1, 9, 3);
		add(1, 10, 4);

		for(int b : {1, 3, 4, 5, 6}) add(2, 0, b);
		add(2, 1, 5);
		add(2, 2, 5);
		add(2, 3, 5);
		// add(3, 22, 5);

		for(int b : {1, 3, 4, 5, 6}) add(3, 22, b);
		add(3, 21, 5);
		add(3, 20, 5);
		add(3, 19, 5);


	} else assert(false);
	vector<vector<int >> lines;
	lines.insert(lines.end(), row.begin(), row.end());
	lines.insert(lines.end(), col.begin(), col.end());
	lines.insert(lines.end(), diag1.begin(), diag1.end());
	lines.insert(lines.end(), diag2.begin(), diag2.end());
	vector<vector<int> > grid(N, vector<int>(N));
	set<int> els;
	for(int i = 0; i < N; i++){
		for(int j = 0; j < N; j++){
			for(int x : row[i]) grid[i][j] |= (1 << x);
			for(int x : col[j]) grid[i][j] |= (1 << x);
			for(int x : diag1[i-j+(N-1)]) grid[i][j] |= (1 << x);
			for(int x : diag2[i+j]) grid[i][j] |= (1 << x);
			els.insert(grid[i][j]);
		}
	}
	// for(int i = 0; i < N; i++){
	// 	for(int j = 0; j < N; j++){
	// 		cout << setw(2) << (grid[i][j] % (1 << (K-1)));
	// 		cout << " X"[(grid[i][j] >> (K-1))] << ' ';
	// 	}
	// 	cout << '\n';
	// }
	// cout << flush;
	// cerr << els.size() << '\n';
	assert((int)els.size() == (1 << K));
	assert((int)lines.size() == 6 * N - 2);
	cout << "POSSIBLE" << '\n';
	for(auto v : lines){
		sort(v.begin(), v.end());
		v.resize(unique(v.begin(), v.end()) - v.begin());
		cout << v.size();
		for(int a : v) cout << ' ' << (a+1);
		cout << '\n';
	}
}
