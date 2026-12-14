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

    int rt1=-1,rt2=-1,L=-1;
    {
        vector<int> depth(n+1),pre(n+1);
        vector<bool> vis(n+1);
        queue<int> q;

        auto bfs = [&](int rt){
            q.push(rt);
            fill(depth.begin()+1,depth.end(),0);
            fill(pre.begin()+1,pre.end(),-1);
            fill(vis.begin()+1,vis.end(),false);
            int last = -1;

            while (!q.empty()){
                int u = q.front();
                q.pop();
                last = u;
                vis[u] = true;

                for (auto& v:adj[u]){
                    if (!vis[v]){
                        q.push(v);
                        depth[v] = depth[u]+1;
                        pre[v] = u;
                    }
                }
            }
            return last;   
        };

        int s = bfs(1);
        int t = bfs(s);
        L = *max_element(depth.begin()+1,depth.end());

        int c = 0;
        int cur = t;
        while (1){
            if (c==L/2){
                rt1 = cur;
                rt2 = pre[cur];
                break;
            }
            c++;
            cur = pre[cur];
        }
    }

    vector<int> depth(n+1);
    function<void(int,int)> dfs = [&](int u,int par){
        for (auto& v:adj[u]){
            if (v==par) continue;
            depth[v] = depth[u]+1;
            dfs(v,u);
        }
    };
    dfs(rt1,rt2);
    dfs(rt2,rt1);

    vector<int> cnt(n+1);
    vector<set<int>> st(2);

    function<void(int,int,int)> dfs2 = [&](int u,int par,int op){
        if (depth[u]==L/2){
            cnt[u]++;
            st[op].insert(depth[u]);
            return;
        }
        for (auto& v:adj[u]){
            if (v==par) continue;
            dfs2(v,u,op);
            cnt[u] += cnt[v];
        }

        if (cnt[u]>=2){
            st[op].insert(depth[u]);
        }
        cnt[u] = !!cnt[u];
    };
    dfs2(rt1,rt2,0);
    dfs2(rt2,rt1,1);

    set<int> res;
    for (auto& u:st[0]){
        for (auto& v:st[1]){
            res.insert(u+v+1);
        }
    }

    cout << res.size() << ' ';
    for (auto& v:res){
        cout << v << ' ';
    } 
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}