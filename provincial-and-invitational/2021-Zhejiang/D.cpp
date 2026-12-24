//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,m;
    cin >> n >> m;
    vector<vector<pair<int,int>>> adj(n+1);
    for (int i=0;i<m;i++){
    	int u,v,w;
    	cin >> u >> v >> w;
    	adj[u].push_back({w,v});
    	adj[v].push_back({w,u});
    }
    vector<vector<ll>> dp(n+1,vector<ll>(21,INF));
    vector<ll> dis(n+1,INF);
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> pq;
    vector<int> wait;

    auto valid = [&](int s,int u){
    	int l1 = 31-__builtin_clz(s);
    	int l2 = 31-__builtin_clz(u);
    	return l1<=l2 && (u>>l2-l1)==s;
    };

    for (int s=1;s<=n;s++){
    	wait.push_back(s);
    	dis[s] = 0;
    	pq.push({0,s});
    	while (!pq.empty()){
    		auto [d,u] = pq.top();
    		pq.pop();
    		if (d>dis[u]) continue;
    		for (auto& [w,v]:adj[u]){
    			if (!valid(s,v)) continue;
    			if (d+w<dis[v]){
    				if (dis[v]==INF) wait.push_back(v);
    				dis[v] = d+w;
    				pq.push({dis[v],v});	
    			}
    		}
    	}
    	for (auto& v:wait){
    		int l1 = 31-__builtin_clz(s);
    		int l2 = 31-__builtin_clz(v);
    		dp[v][l2-l1] = min(dp[v][l2-l1],dis[v]);
    		dis[v] = INF;
    	}
    	wait.clear();
    }

    int q;
    cin >> q;
    while (q--){
    	int s,t;
    	cin >> s >> t;
    	int l1 = 31-__builtin_clz(s);
    	int l2 = 31-__builtin_clz(t);
    	while (l1>=0 && l2>=0 && (s>>l1)==(t>>l2)) l1--, l2--;
    	l1++, l2++;
    	ll res = INF;
    	while (l1<=20 && l2<=20){
    		if (dp[s][l1]!=INF && dp[t][l2]!=INF) res = min(res,dp[s][l1]+dp[t][l2]);
    		l1++, l2++;
    	}
    	if (res==INF) cout << -1 << '\n';
    	else cout << res << '\n';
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