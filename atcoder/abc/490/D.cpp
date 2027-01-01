//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n,m; ll Y;
    cin >> n >> m >> Y;
    vector<ll> P(8);
    for (int i=0;i<8;i++){
    	cin >> P[i];
    }
    vector<vector<pair<int,int>>> adj(n+1);
    for (int i=0;i<m;i++){
    	int u,v,c;
    	cin >> u >> v >> c;
    	c--;
    	adj[u].push_back({c,v});
    	adj[v].push_back({c,u});
    }
    int mn = inf;
    for (int s=0;s<1<<8;s++){
    	ll sum = 0;
    	for (int i=0;i<8;i++){
    		if (s>>i&1) sum += P[i];
    	}
    	if (sum>Y) continue;
    	vector<int> dis(n+1,inf);
    	queue<int> q;
    	dis[1] = 0;
    	q.push(1);
    	while (!q.empty()){
    		int u = q.front();
    		q.pop();
    		for (auto& [c,v]:adj[u]){
    			if (s>>c&1 && dis[u]+1<dis[v]){
    				dis[v] = dis[u]+1;
    				q.push(v);
    			}
    		}
    	}
    	mn = min(mn,dis[n]);
    }
    if (mn!=inf) cout << mn << '\n';
    else cout << -1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}