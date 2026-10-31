#include <bits/stdc++.h>
using namespace std;

int main() {
    int N = int(1.5e5)-1;
    vector<int> out;
    out.push_back(N);
    for (int i = 0; i < N; i++) {
        out.push_back(i);
        out.push_back(i+1);
    }
    cout << out.size() << '\n';
    for (int i = 0; i < int(out.size()); i++) {
        cout << out[i] << " \n"[i+1==int(out.size())];
    }
}
