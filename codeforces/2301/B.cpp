//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const vector<pair<int,int>> dir = {{-1,0},{0,1},{1,0},{0,-1}};

void solve(){
    int n,m,x,y;
    cin >> n >> m >> x >> y;

    auto valid = [&](int a,int b){
    	return a>=1 && a<=n && b>=1 && b<=m;
    };
    int cnt = n*m-1;
    int T = 0;
    for (auto& [dx,dy]:dir){
    	int nx = x+dx;
    	int ny = y+dy;
    	if (valid(nx,ny)) T++;
    }
    cnt -= T;
    // cerr << "cnt: " << cnt << '\n';
    if (T!=4){
    	cout << "Alice\n";
    	return;
    }
    if (cnt%2==0) cout << "Bob\n";
    else cout << "Alice\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}