#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

void solve() {
    int n,m,k;
    cin >> n >> m >> k;

    vector<vector<int>> adj(n+1);
    for (int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> cnt(n+1);
    vector<bool> spe(n+1,false);
    vector<bool> vis(n+1,false);
    queue<int> q;
    for (int i=1;i<=k;i++){
        int x;
        cin >> x;
        q.push(x);
        cnt[x] = 2;
        spe[x] = true;
        vis[x] = true;
    }

    while (!q.empty()){
        int u = q.front();
        q.pop();

        for (auto& v:adj[u]){
            if (!vis[v]){
                if (++cnt[v]>=2){
                    q.push(v);
                    vis[v] = true;
                }
            }
        }
    }

    int res = 0;
    vector<int> temp;
    for (int i=1;i<=n;i++){
        if (cnt[i]>=1 && !spe[i]){
            temp.push_back(i);
            res++;
        }
    }

    cout << res << '\n';
    for (auto& v:temp){
        cout << v << ' ';
    }
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt