//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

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
    vector<int> C(n+1);
    for (int i=1;i<=n;i++){
    	cin >> C[i];
    }

    vector<int> pre(n+1,-1),dis(n+1,inf);
    auto bfs = [&](int s){
    	fill(pre.begin(),pre.end(),-1);
    	fill(dis.begin(),dis.end(),inf);
    	queue<int> q;
    	dis[s] = 0;
    	q.push(s);
    	while (!q.empty()){
    		int u = q.front();
    		q.pop();
    		for (auto& v:adj[u]){
    			if (dis[u]+1<dis[v]){
    				dis[v] = dis[u]+1;
    				q.push(v);
    				pre[v] = u;
    			}
    		}
    	}
    	vector<int> path;
    	int u = max_element(dis.begin()+1,dis.end())-dis.begin();
    	while (u!=-1){
    		path.push_back(u);
    		u = pre[u];
    	}
    	reverse(path.begin(),path.end());
    	return path;
    };

    int s = bfs(1).back();
    auto path = bfs(s);
    int L = path.size()-1;
    ll res = 0;
    if (path.size()&1){
    	int T = path[L>>1];
    	vector<int> depth(n+1),cnt(n+1),wait;
    	function<void(int,int)> dfs = [&](int u,int fa){
    		if (depth[u]==L/2){
    			res += cnt[C[u]];
    			wait.push_back(C[u]);
    		}
    		for (auto& v:adj[u]){
    			if (v==fa) continue;
    			depth[v] = depth[u]+1;
    			dfs(v,u);
    		}
    	};
    	for (auto& v:adj[T]){
    		depth[v] = 1;
    		dfs(v,T);
    		for (auto& c:wait){
    			cnt[c]++;
    		}
    		wait.clear();
    	}
    }
    else{
    	int r1 = path[L/2];
    	int r2 = path[(L+1)/2];
		vector<int> cnt(n+1),depth(n+1);
		function<void(int,int,int)> dfs = [&](int u,int fa,int op){
			if (depth[u]==(L-1)/2){
				if (op==0){
					cnt[C[u]]++;
				}
				else{
					res += cnt[C[u]];
				}
			}
			for (auto& v:adj[u]){
				if (v==fa) continue;
				depth[v] = depth[u]+1;
				dfs(v,u,op);
			}
		};
		dfs(r1,r2,0);  		
		dfs(r2,r1,1);  		
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}