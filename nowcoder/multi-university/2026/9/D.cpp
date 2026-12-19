#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long

void solve() {
    int n,m;
    cin >> n >> m;

    vector<vector<int>> adj(n+1);
    for (int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    };

    vector<map<int,int>> mp(n+1);
    vector<int> delta(n+1);
    vector<vector<int>> wait(n+1);
    for (int i=1;i<=m;i++){
        int x,s;
        cin >> x >> s;
        if (mp[x].count(s)) wait[x].push_back(s);
        mp[x][s] = i;
    }

    function<void(int,int)> dfs = [&](int u,int par){
        for (auto& v:adj[u]){
            if (v==par) continue;
            dfs(v,u);
            delta[v]++;
            if (mp[v].size()>mp[u].size()){
                swap(mp[u],mp[v]);
                swap(delta[u],delta[v]);
            }

            for (auto& [t,id]:mp[v]){
                int nt = t+delta[v]-delta[u];
                if (mp[u].count(nt)) wait[u].push_back(t+delta[v]);
                mp[u][nt] = id;
            }
            mp[v].clear();
        }

        for (auto& t:wait[u]){
            mp[u].erase(t-delta[u]);
        }
        wait[u].clear();
    };
    dfs(1,-1);

    string res(m,'0');
    for (auto& [t,id]:mp[1]){
        res[id-1] = '1';
    }

    cout << res << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt