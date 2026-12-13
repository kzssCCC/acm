//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    vector<array<int,3>> eds(m);
    for (int i=0;i<m;i++){
        int u,v,w;
        cin >> u >> v >> w;
        eds[i] = {w,u,v};
    }
    sort(eds.begin(),eds.end());

    vector<ll> dp(n+1);
    int i = 0;
    while (i<m){
        int j = i;
        map<int,vector<int>> adj;
        map<int,ll> pre;
        while (j<m && eds[j][0]==eds[i][0]){
            auto& [w,u,v] = eds[j];
            pre[u] = dp[u], pre[v] = dp[v];
            adj[u].push_back(v), adj[v].push_back(u);
            j++;
        }

        int w = eds[i][0];
        for (auto& [u,vec]:adj){
            for (auto& v:vec){
                dp[u] = max(dp[u],pre[v]+w);
            } 
        }

        i = j;
    }

    ll res = *max_element(dp.begin()+1,dp.end());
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