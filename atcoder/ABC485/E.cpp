//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n,m;
    cin >> n >> m;

    vector<vector<pair<int,int>>> adj(n+1);
    for (int i=0;i<m;i++){
    	int u,v,c;
    	cin >> u >> v >> c;
    	adj[u].emplace_back(c,v);
    }

    vector<int> dis(n+1,inf),first(n+1,-1);
    vector<bool> second(n+1,false);
    queue<array<int,3>> q;
    dis[1] = 0, first[1] = 0, second[1] = true, q.push({0,0,1});
    while (!q.empty()){
    	auto [d,p,u] = q.front();
    	q.pop();
    	for (auto& [c,v]:adj[u]){
    		if (p!=c){
    			if (first[v]==-1){
    				first[v] = c;
    				dis[v] = d+1;
    				q.push({d+1,c,v});
    			}
    			else if (c!=first[v] && !second[v]){
    				second[v] = true;
    				q.push({d+1,c,v});
    			}
    		}
    	}
    }

    cout << (dis[n]==inf?-1:dis[n]) << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}