//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n,m,s,t;
  	array<ll,3> S,T;
  	cin >> n >> m >> S[0] >> S[1] >> S[2] >> T[0] >> T[1] >> T[2];
  	vector<array<ll,3>> a(n+1);
  	map<pair<ll,ll>,map<ll,int>> mp;
  	for (int i=1;i<=n;i++){
  		for (int j=0;j<3;j++){
  			cin >> a[i][j];
  		}
 		auto& [x,y,z] = a[i];
 		mp[{x,y}][z] = i;
  		if (x==S[0] && y==S[1] && z==S[2]-1) s = i;
  		if (x==T[0] && y==T[1] && z==T[2]-1) t = i;
  	}
  	vector<array<ll,3>> eds(m+1);
  	for (int i=1;i<=m;i++){
  		for (int j=0;j<3;j++){
  			cin >> eds[i][j];
  		}
  	}

  	vector<vector<int>> adj(n+1);
  	for (int i=1;i<=n;i++){
  		auto [x,y,z] = a[i];
  		z++;
  		for (int j=1;j<=m;j++){
  			auto [dx,dy,dz] = eds[j];
  			ll nx = x+dx, ny = y+dy, nz = z+dz;
  			auto it = mp.find({nx,ny});
  			if (it!=mp.end()){
  				auto& mp2 = it->second;
  				auto it2 = mp2.lower_bound(nz);
  				if (it2!=mp2.begin() && (it2==mp2.end() || it2->first!=nz)){
  					it2--;
  					adj[i].push_back(it2->second);
  				}
  			}
  		}
  	}

  	vector<int> dis(n+1,inf);
  	queue<int> q;
  	dis[s] = 0;
  	q.push(s);
  	while (!q.empty()){
  		int u = q.front();
  		q.pop();
  		for (auto& v:adj[u]){
  			if (dis[u]+1<dis[v]){
  				dis[v] = dis[u]+1;
  				q.push(v);
  			}
  		}
  	}
  	cout << (dis[t]==inf?-1:dis[t]) << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}