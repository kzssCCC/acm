//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n,m,s;
    cin >> n >> m >> s;
    vector<ll> h(n+1);
    for (int i=1;i<=n;i++){
    	cin >> h[i];
    }
    vector<vector<int>> adj(n+1),G(n+1);
    for (int i=0;i<m;i++){
    	int u,v;
    	cin >> u >> v;
    	adj[u].push_back(v);
    	adj[v].push_back(u);
    	G[u].push_back(v);
    	G[v].push_back(u);
    }
    for (int i=1;i<=n;i++){
    	sort(G[i].begin(),G[i].end(),[&](int u,int v){
    		return h[u]>h[v];
    	});
    }
    vector<int> dis(n+1,inf);
    queue<int> q;
    dis[s] = 0;
    q.push(s);
    while (!q.empty()){
    	int u = q.front();
    	q.pop();
    	for (auto& v:adj[u]){
    		if (h[v]>h[u]) continue;
    		if (dis[u]+1<dis[v]){
    			dis[v] = dis[u]+1;
    			q.push(v);
    		}
    		while (!G[v].empty()){
    			int k = G[v].back();
    			if (h[k]>2*h[u]-h[v]) break;
    			G[v].pop_back();
    			if (dis[u]+1<dis[k]){
    				dis[k] = dis[u]+1;
    				q.push(k);
    			}
    		}
    	}
    }

    for (int i=1;i<=n;i++){
    	cout << (dis[i]==inf?-1:dis[i]) << " \n"[i==n];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}