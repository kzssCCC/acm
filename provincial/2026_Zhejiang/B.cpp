//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = uint64_t;

struct edge{
	int u,v; u64 w;
	edge(int u=0,int v=0,u64 w=0):u(u),v(v),w(w){}
};

struct info{
	int l,r,id; u64 ans;
	info(int l=0,int r=0,int id=0,u64 ans=0):l(l),r(r),id(id),ans(ans){}
};

void solve(){
    int n,m,q;
    cin >> n >> m >> q;
    vector<edge> eds(m+1);
    for (int i=1;i<=m;i++){
    	int u,v; u64 w;
    	cin >> u >> v >> w;
    	eds[i] = {u,v,w};
    }

    vector<info> que(q+1);
    vector<vector<int>> wait(m+1);
    for (int i=1;i<=q;i++){
    	int l,r;
    	cin >> l >> r;
    	que[i] = {l,r,i};
    	wait[r].push_back(i);
    }

    vector<int> have;
    vector<vector<pair<int,int>>> adj(n+1);
    auto getpath = [&](int s,int t){
    	vector<int> path;
    	stack<pair<int,int>> stk;
    	function<bool(int,int)> dfs = [&](int u,int fa){
    		if (u==t){
    			while (1){
    				assert(!stk.empty());
    				auto [ed,v] = stk.top();
    				stk.pop();
    				path.push_back(ed);
    				if (v==s) break;
    			}
    			return true;
    		}
    		for (auto& [ed,v]:adj[u]){
    			if (ed==fa) continue;
    			stk.push({ed,u});
    			if (dfs(v,ed)) return true;
    			stk.pop();
    		}
    		return false;
    	};
    	dfs(s,-1);
    	return path;
    };

    vector<int> b(m+1);
    for (int r=1;r<=m;r++){
    	int u = eds[r].u;
    	int v = eds[r].v;
    	auto path = getpath(u,v);
    	if (path.empty()){
    		have.push_back(r);
    		adj[u].push_back({r,v});
    		adj[v].push_back({r,u});
    	}
    	else{
    		auto it = min_element(path.begin(),path.end());
    		int k = *it;
    		path.erase(it);
    		path.push_back(r);
    		for (auto& ed:path){
    			b[ed] = max(b[ed],k);
    		}
    		it = find(have.begin(),have.end(),k);
    		have.erase(it);
    		have.push_back(r);

    		auto it2 = adj[eds[k].u].begin();
    		while (it2->first!=k) it2++;
    		adj[eds[k].u].erase(it2);

    		it2 = adj[eds[k].v].begin();
    		while (it2->first!=k) it2++;
    		adj[eds[k].v].erase(it2);

    		adj[u].push_back({r,v});
    		adj[v].push_back({r,u});
    	}

    	for (auto& id:wait[r]){
    		int l = que[id].l;
    		for (auto& ed:have){
    			if (ed>=l && b[ed]<l) que[id].ans += eds[ed].w;
    		}
    	}
    }

    for (int i=1;i<=q;i++){
    	cout << que[i].ans << "\n";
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