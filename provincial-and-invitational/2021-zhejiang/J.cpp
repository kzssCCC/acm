#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

const int inf = 2e9;

void solve() {
    int n,m,T;
    cin >> n >> m >> T;
    vector<int> a(n+1);
    for (int i=2;i<=n;i++){
        cin >> a[i];
    }
    vector<vector<int>> adj(n+1);
    for (int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> dis(n+1,inf);
    queue<int> q;
    dis[1] = 0;
    q.push(1);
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
    vector<int> dp(T+1,-inf);
    dp[0] = 0;
    for (int i=2;i<=n;i++){
        if (dis[i]==inf) continue;
        for (int j=2*dis[i];j<=T;j++){
            if (dp[j-2*dis[i]]!=-inf) dp[j] = max(dp[j],dp[j-2*dis[i]]+a[i]);
        }
    }
    for (int t=1;t<=T;t++){
        dp[t] = max(dp[t],dp[t-1]);
        cout << dp[t] << " \n"[t==T];
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -O2 -o out && ./out < in.txt