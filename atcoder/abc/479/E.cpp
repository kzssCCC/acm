//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
   	int n;
   	cin >> n;
   	vector<vector<pair<int,int>>> adj(n+1);
   	for (int i=1;i<n;i++){
   		int u,v;
   		cin >> u >> v;
   		adj[u].push_back({i,v});
   		adj[v].push_back({i,u});
   	}
   	vector<int> sz(n+1);
   	vector<ll> a(n+1);
   	function<void(int,int)> dfs = [&](int u,int fa){
   		sz[u] = 1;
   		for (auto& [ed,v]:adj[u]){
   			if (ed==fa) continue;
   			dfs(v,ed);
   			sz[u] += sz[v];
   			if (sz[v]>n-sz[v]){
   				a[v] += ed;
   			}
   			else{
   				a[1] += ed;
   				a[v] -= ed;
   			}
   		}
   	};
   	dfs(1,-1);

   	function<void(int,int)> dfs2 = [&](int u,int fa){
   		for (auto& [ed,v]:adj[u]){
   			if (ed==fa) continue;
   			a[v] += a[u];
   			dfs2(v,ed);
   		}
   	};
   	dfs2(1,-1);
   	for (int i=1;i<=n;i++){
   		cout << a[i] << " \n"[i==n];
   	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}