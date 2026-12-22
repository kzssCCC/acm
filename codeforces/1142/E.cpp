//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(){
    int n;
    cin >> n;
    vector<int> c(n+1);
    for (int i=1;i<=n;i++){
    	cin >> c[i];
    }
    vector<vector<int>> adj(n+1);
    vector<int> deg(n+1);
    for (int i=0;i<n-1;i++){
    	int u,v;
    	cin >> u >> v;
    	adj[u].push_back(v);
    	adj[v].push_back(u);
    	deg[u]++, deg[v]++;
    }
    int mxc = *max_element(c.begin()+1,c.end());
    int rt = 0;
    for (int i=1;i<=n;i++){
    	if (deg[i]==1 && c[i]==mxc){
    		rt = i;
    		break;
    	}
    }
    if (rt==0) rt = max_element(c.begin()+1,c.end())-c.begin();
    vector<int> a(n+1),d(n+1),depth(n+1),vec{rt};
    
    {
    	function<void(int,int)> dfs = [&](int u,int fa){
			int cnt = 0;
			for (auto& v:adj[u]){
				if (v==fa) continue;
				cnt++;
				depth[v] = depth[u]+1;
				d[v] = c[u]-c[v];
				dfs(v,u);
			}
		};
		dfs(rt,-1);
    }

    for (int i=1;i<=n;i++){
    	if (d[i]!=0 && d[i]!=1 || deg[i]==1 && i!=rt && d[i]!=1){
    		cout << -1 << "\n";
    		return;
    	}
    	if (d[i]==1) vec.push_back(i);
    }
   	if (vec.size()!=c[rt]){
   		cout << -1 << '\n';
   		return;
   	}
   	sort(vec.begin(),vec.end(),[&](int i,int j){
   		return depth[i]<depth[j];
   	});
   	int tot = n;
   	for (auto& i:vec){
   		a[i] = tot--;
   	}
   	int cnt = 1;

   	function<void(int,int)> dfs = [&](int u,int fa){
   		if (a[u]==0) a[u] = cnt++;
   		for (auto& v:adj[u]){
   			if (v==fa) continue;
   			dfs(v,u);
   		}
   	};
   	dfs(rt,-1);

   	for (int i=1;i<=n;i++){
   		cout << a[i] << " \n"[i==n];
   	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}