//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1),b(n+1),d(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }   
    for (int i=1;i<=n;i++){
        cin >> b[i];
    }

    vector<vector<int>> adj(n+1);
    for (int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    ll res = 0;
    function<void(int,int)> dfs = [&](int u,int fa){
        int sum = 0;
        d[u] = b[u];
        for (auto& v:adj[u]){
            if (v==fa) continue;
            dfs(v,u);
            d[u] = __gcd(d[u],d[v]);
            sum = (sum+a[v])%b[u];
        }      
        d[u] = __gcd(d[u],sum);

        d[u] %= b[u];
        res += a[u]+(d[u]==0?0:(b[u]-1-a[u])/d[u]*d[u]);
    };
    dfs(1,-1);

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    