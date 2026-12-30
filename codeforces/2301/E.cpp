//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,m;
    cin >> n >> m;
    vector<ll> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    int mx = *max_element(a.begin()+1,a.end());
    vector<vector<int>> adj(n+1);
    for (int i=0;i<m;i++){
    	int u,v;
    	cin >> u >> v;
    	adj[u].push_back(v);
    	adj[v].push_back(u);
    }
    vector<ll> dis(n+1,INF);
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> pq;
    for (int i=1;i<=n;i++){
    	if (a[i]==mx){
    		pq.push({0,i});
    		dis[i] = 0;
    	}
    }
    while (!pq.empty()){
    	auto [d,u] = pq.top();
    	pq.pop();
    	if (d>dis[u]) continue;
    	for (auto& v:adj[u]){
    		ll nd = max(mx-a[v],d+1);
    		if (nd<dis[v]){
    			dis[v] = nd;
    			pq.push({nd,v});
    		}
    	}
    }
    ll res = *max_element(dis.begin()+1,dis.end());
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}