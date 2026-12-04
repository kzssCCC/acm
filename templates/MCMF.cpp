//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct MCMF{
	struct edge{
	    int to,rev,flag; ll cap,cost;
	    edge(int to=0,int rev=0,int flag=0,ll cap=0,ll cost=0):to(to),rev(rev),flag(flag),cap(cap),cost(cost){}
	};

    int n,s,t; ll mxf,C; const ll INF = 9e18;
    vector<vector<edge>> adj;
    vector<ll> dis,h;
    vector<int> cur;
    vector<bool> vis;

    MCMF(int _n,int _s,int _t){
        n = _n, s = _s, t = _t;
        adj.resize(n+1), dis.resize(n+1), h.resize(n+1), cur.resize(n+1), vis.resize(n+1);
    }

    void add(int u,int v,ll cap,ll cost){
        adj[u].emplace_back(v,adj[v].size()+(u==v),0,cap,cost);
        adj[v].emplace_back(u,adj[u].size()-1,1,0,-cost);
    }

    void spfa(){
        fill(h.begin()+1,h.end(),0);
        vector<bool> inq(n+1,true);
        queue<int> q;
        for (int i=1;i<=n;i++){
            inq[i] = true;
            q.push(i);
        }    

        while (!q.empty()){
            int u = q.front();
            q.pop();
            inq[u] = false;
            for (auto& ed:adj[u]){
                int v = ed.to;
                if (ed.cap && h[u]+ed.cost<h[v]){
                    h[v] = h[u]+ed.cost;
                    if (!inq[v]){
                        inq[v] = true;
                        q.push(v);
                    }
                }           
            }
        }
    }

    bool dij(){
        fill(dis.begin()+1,dis.end(),INF);
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> pq;
        dis[s] = 0;
        pq.emplace(0,s);

        while (!pq.empty()){
            auto [d,u] = pq.top();
            pq.pop();
            if (d>dis[u]) continue;
            for (auto& ed:adj[u]){
                int v = ed.to;
                if (ed.cap && d+ed.cost+h[u]-h[v]<dis[v]){
                    dis[v] = d+ed.cost+h[u]-h[v];
                    pq.emplace(dis[v],v);
                }
            }
        } 
        return dis[t]!=INF;
    }

    ll dfs(int u,ll mf){
        if (u==t) return mf;
        ll sum = 0;
        vis[u] = true;
        for (int& i=cur[u];i<adj[u].size();i++){
            auto& ed = adj[u][i];
            int v = ed.to;
            if (!vis[v] && dis[u]+h[u]-h[v]+ed.cost==dis[v] && ed.cap){
                ll f = dfs(v,min(mf,ed.cap));
                sum += f;
                mf -= f;
                ed.cap -= f;
                adj[v][ed.rev].cap += f;
                if (mf==0) break;
            }
        }
        vis[u] = false;
        return sum;
    }

    void work(){
        spfa();
        mxf = 0, C = 0;  
        while (dij()){
            fill(cur.begin()+1,cur.end(),0);
            fill(vis.begin()+1,vis.end(),false);
            ll f = dfs(s,INF);
            mxf += f;
            C += f*(dis[t]+h[t]-h[s]);
            for (int i=1;i<=n;i++){
                if (dis[i]!=INF) h[i] += dis[i];
            }
        }
    }
};

void solve(){
    MCMF g(4,1,4);
    g.add(1,2,1,0), g.add(2,3,1,-2), g.add(3,4,1,0), g.add(1,3,1,1), g.add(2,4,1,2);
    g.work();
    assert(g.mxf==2), assert(g.C==3);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}