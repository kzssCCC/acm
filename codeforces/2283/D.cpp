//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<vector<int>> adj(n+1);
    for (int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    if (n&1^1){
        cout << n+1 << '\n';
        return;
    }

    vector<int> fa(n+1),depth(n+1);

    {
        function<void(int)> dfs = [&](int u){
            for (auto& v:adj[u]){
                if (v==fa[u]) continue;
                depth[v] = depth[u]+1;
                fa[v] = u;
                dfs(v);
            }
        };
        dfs(1);
    }

    vector<vector<int>> next(21,vector<int>(n+1));
    for (int i=1;i<=n;i++){
        next[0][i] = fa[i];
    }

    for (int k=1;k<=20;k++){
        for (int i=1;i<=n;i++){
            next[k][i] = next[k-1][next[k-1][i]];
        }
    }

    auto lca = [&](int x,int y){
        if (depth[x]<depth[y]){
            swap(x,y);
        }

        int diff = depth[x]-depth[y];
        for (int k=20;k>=0;k--){
            if (diff>>k&1){
                x = next[k][x];
            }
        }

        if (x==y) return x;

        for (int k=20;k>=0;k--){
            if (next[k][x]!=next[k][y]){
                x = next[k][x];
                y = next[k][y];
            }
        }
        return fa[x];
    };

    auto cal = [&](const vector<pair<int,int>>& vec){
        vector<int> diff(n+1);
        vector<bool> black(n+1,false);

        for (auto& [u,v]:vec){
            black[u] = black[v] = true;
            int t = lca(u,v);
            diff[u]++,diff[v]++,diff[t]--,diff[fa[t]]--;
        }

        int cnt = 0;
        function<void(int)> dfs = [&](int u){
            for (auto& v:adj[u]){
                if (v==fa[u]) continue;
                dfs(v);
                diff[u] += diff[v];
            }

            if (diff[u]>0) cnt++;
        };
        dfs(1);

        return cnt;
    };

    auto get = [&](int k){
        vector<pair<int,int>> vec;
        for (int i=1;i<=n;i++){
            if (k-i>=1 && k-i<=n && k-i!=i){
                vec.emplace_back(min(i,k-i),max(i,k-i));
            }
        }

        sort(vec.begin(),vec.end());
        vec.erase(unique(vec.begin(),vec.end()),vec.end());
        return vec;
    };

    int mx = cal(get(n));
    int best = n;

    for (int k=n+1;k<=n+2;k++){
        int cur = cal(get(k));
        if (cur>mx){
            mx = cur;
            best = k;
        }
    }

    cout << best << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}