//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct dinic{
	struct edge{
		int to,rev,flag; ll cap;
		edge(int to=0,int rev=0,int flag=0,ll cap=0):to(to),rev(rev),flag(flag),cap(cap){}
	};

	int n,s,t; ll mxf; const ll INF = 9e18;
	vector<vector<edge>> adj;
	vector<int> cur,depth;

	dinic(int _n,int _s,int _t){
		n = _n, s = _s, t = _t;
		adj.resize(n+1), cur.resize(n+1), depth.resize(n+1);
	}

	void add(int u,int v,ll cap){
        adj[u].emplace_back(v,adj[v].size()+(u==v),0,cap);
        adj[v].emplace_back(u,adj[u].size()-1,1,0);
    }

	bool bfs(){
		fill(depth.begin()+1,depth.end(),-1);
		queue<int> q;
		depth[s] = 0;
		q.push(s);
		while (!q.empty()){
			int u = q.front();
			q.pop();
			for (auto& ed:adj[u]){
				int v = ed.to;
				if (depth[v]==-1 && ed.cap){
					depth[v] = depth[u]+1;
					q.push(v);
				}
			}
		}
		return depth[t]!=-1;
	}

	ll dfs(int u,ll mf){
		if (u==t) return mf;
		ll sum = 0;
		for (int& i=cur[u];i<adj[u].size();i++){
			auto& ed = adj[u][i];
			int v = ed.to;
			if (depth[v]==depth[u]+1 && ed.cap){
				ll f = dfs(v,min(mf,ed.cap));
				sum += f;
				mf -= f;
				ed.cap -= f;
				adj[v][ed.rev].cap += f;
				if (mf==0) break;
			}
		}
		return sum;
	}

	void work(){
		mxf = 0;
		while (bfs()){
			fill(cur.begin()+1,cur.end(),0);
			mxf += dfs(s,INF);
		}
	}
};

void solve(){
    dinic g(6,1,6);
    g.add(1,2,1), g.add(1,3,2), g.add(2,4,1), g.add(2,5,1), g.add(3,4,2), g.add(4,6,2), g.add(5,6,1);
    g.work();
    assert(g.mxf==3);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}