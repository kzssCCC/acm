//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,Q;
    cin >> n >> Q;
    vector<vector<pair<int,int>>> adj(n+1);
    while (Q--){
    	int t,u,v;
    	cin >> t >> u >> v;
    	adj[u].push_back({t,v});
    }
    vector<int> dfn(n+1),low(n+1);
    stack<int> stk;
    vector<bool> instk(n+1,false);
    vector<int> belong(n+1);
    int timer = 1;
    int tot = 1;
    function<void(int)> dfs = [&](int u){
    	dfn[u] = low[u] = timer++;
    	stk.push(u);
    	instk[u] = true;
    	for (auto& [op,v]:adj[u]){
    		if (dfn[v]==0){
    			dfs(v);
    			low[u] = min(low[u],low[v]);
    		}
    		else if (instk[v]){
    			low[u] = min(low[u],dfn[v]);
    		}
    	}
    	if (dfn[u]==low[u]){
    		while (1){
    			assert(!stk.empty());
    			int cur = stk.top();
    			stk.pop();
    			instk[cur] = false;
    			belong[cur] = tot;
    			if (cur==u) break;
    		}
    		tot++;
    	}
    };
    for (int i=1;i<=n;i++){
    	if (dfn[i]==0) dfs(i);
    }
    tot--;
    vector<vector<int>> G(tot+1);
    for (int u=1;u<=n;u++){
    	for (auto& [op,v]:adj[u]){
    		if (belong[u]==belong[v]){
    			if (op==1){
    				cout << "No\n";
    				return;
    			}
    		}
    		else{
    			G[belong[u]].push_back(belong[v]);
    		}
    	}
    }
    vector<int> ing(tot+1);
    for (int i=1;i<=tot;i++){
    	sort(G[i].begin(),G[i].end());
    	G[i].erase(unique(G[i].begin(),G[i].end()),G[i].end());
    	for (auto& v:G[i]){
    		ing[v]++;
    	}
    }
    vector<int> res(n+1),ans(tot+1);
    int t = 1;
    queue<int> q;
    for (int i=1;i<=tot;i++){
    	if (ing[i]==0) q.push(i);
    }
    while (!q.empty()){
    	int u = q.front();
    	q.pop();
    	ans[u] = t++;
    	for (auto& v:G[u]){
    		if (--ing[v]==0) q.push(v);
    	}
    }
    cout << "Yes\n";
    for (int i=1;i<=n;i++){
    	res[i] = ans[belong[i]];
    	cout << res[i] << " \n"[i==n];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}