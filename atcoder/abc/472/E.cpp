//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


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

    vector<int> color(n+1,-1);
    stack<int> stk;
    color[1] = 0;
    vector<int> res;

    function<bool(int)> dfs = [&](int u){
        stk.push(u);
        for (auto& v:adj[u]){
            if (color[v]==-1){
                color[v] = color[u]^1;
                if (dfs(v)){
                    return true;
                }
            }
            else if (color[v]==color[u]){
                while (1){
                    int t = stk.top();
                    stk.pop();
                    res.push_back(t);
                    if (t==v) break;
                }
                return true;
            }
        }

        stk.pop();
        return false;
    };
        
    if (dfs(1)){
        cout << res.size() << '\n';
        for (auto& v:res){
            cout << v << ' ';
        }
        cout << '\n';
    }
    else{
        cout << -1 << '\n';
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
