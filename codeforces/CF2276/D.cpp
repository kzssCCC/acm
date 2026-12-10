//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int INF = 1e9;

void solve(){
    int n,m;
    cin >> n >> m;

    vector<vector<int>> adj(n+1);
    for (int i=0;i<m;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i=1;i<=n;i++){
        if (adj[i].empty()){
            cout << "Brain Melt" << '\n';
            return;
        }
    }

    if (m!=n-1){
        cout << "Many" << '\n';
        return; 
    }

    vector<bool> vis(n+1,false);
    vector<int> dis(n+1,INF);

    auto bfs = [&](int s){
        fill(dis.begin()+1,dis.end(),INF);
        dis[s] = 0;
        queue<int> q;
        q.push(s);
        int last = s;

        while (!q.empty()){
            int u = q.front();
            q.pop();
            last = u;
            vis[u] = true;

            for (auto& v:adj[u]){
                if (dis[v]==INF){
                    dis[v] = dis[u]+1;
                    q.push(v);
                }
            }
        }
        return last;
    };

    int s = bfs(1);
    bfs(s);

    if (count(vis.begin()+1,vis.end(),false) || *max_element(dis.begin()+1,dis.end())>2){
        cout << "Many" << '\n';
    }
    else{
        cout << 2 << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    