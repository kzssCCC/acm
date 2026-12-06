//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;
const vector<pair<int,int>> dir = {{-1,0},{0,1},{1,0},{0,-1}};

void solve(){
    int n;
    cin >> n;
    vector<vector<int>> a(n+1,vector<int>(n+1));
    for (int i=1;i<=n;i++){
    	for (int j=1;j<=n;j++){
    		cin >> a[i][j];
    	}
    }

    auto valid = [&](int x,int y){
    	return x>=1 && x<=n && y>=1 && y<=n;
    };

    vector<vector<array<int,2>>> dis(n+1,vector<array<int,2>>(n+1,{inf,inf}));
    queue<array<int,3>> q;
    dis[1][1][1] = 1;
    q.push({1,1,1});
    while (!q.empty()){
    	auto [op,x,y] = q.front();
    	q.pop();
    	if (x==n && y==n) continue;
    	for (auto& [dx,dy]:dir){
    		int nx = x+dx;
    		int ny = y+dy;
    		if (valid(nx,ny) && (op==0 && a[nx][ny]>a[x][y] || op==1 && a[nx][ny]<a[x][y]) && dis[nx][ny][op^1]>dis[x][y][op]+1){
    			dis[nx][ny][op^1] = dis[x][y][op]+1;
    			q.push({op^1,nx,ny});
    		}
    	}
    }

    int res = min(dis[n][n][0],dis[n][n][1]);
    cout << (res==inf?-1:res) << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}