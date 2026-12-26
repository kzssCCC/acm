//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,m,Y;
    cin >> n >> m >> Y;

    vector<vector<pair<ll,int>>> adj(n+1);
    for (int i=0;i<m;i++){
        int u,v,w;
        cin >> u >> v >> w;
        adj[u].emplace_back(w,v);
        adj[v].emplace_back(w,u);
    }

    vector<int> X(n+1);
    for (int i=1;i<=n;i++){
        cin >> X[i];
    }

    for (int i=1;i<=n;i++){
        adj[i].emplace_back(Y+X[i],0);
        adj[0].emplace_back(X[i],i);
    }

    vector<ll> dis(n+1,INF);
    dis[1] = 0;
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> pq;
    pq.emplace(0,1);

    while (!pq.empty()){
        auto [d,u] = pq.top();
        pq.pop();
        if (d>dis[u]) continue;

        for (auto& [w,v]:adj[u]){
            if (d+w<dis[v]){
                dis[v] = d+w;
                pq.emplace(dis[v],v);
            }
        }        
    }

    for (int i=2;i<=n;i++){
        cout << dis[i] << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    