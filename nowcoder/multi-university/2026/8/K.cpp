//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct MCMF{
    int n,s,t;
    ll mxf,cost;
    const ll INF = 9e18;
    vector<int> cur;
    vector<bool> vis;
    vector<ll> dis,h;
    vector<vector<array<ll,5>>> adj;

    MCMF(int _n,int _s,int _t){
        n = _n;
        s = _s;
        t = _t;
        adj.resize(n+1);
        cur.assign(n+1,0);
        h.assign(n+1,0);
        dis.assign(n+1,0);
        vis.assign(n+1,false);
    }

    void add(int u,int v,ll cap,ll cost){
        adj[u].push_back({cap,cost,0,(int)adj[v].size(),v});
        adj[v].push_back({0,-cost,1,(int)adj[u].size()-1,u});
    }

    void spfa(){
        fill(vis.begin()+1,vis.end(),true);
        fill(h.begin()+1,h.end(),0);
        queue<int> q;

        for (int i=1;i<=n;i++){
            q.push(i);
        }

        while (!q.empty()){
            int u = q.front();
            q.pop();
            vis[u] = false;

            for (auto& [cap,cost,f,rev,v]:adj[u]){
                if (cap && h[u]+cost<h[v]){
                    h[v] = h[u]+cost;
                    if (!vis[v]){
                        vis[v] = true;
                        q.push(v);
                    }
                }                
            }
        }
    }

    bool dij(){
        fill(dis.begin()+1,dis.end(),INF);
        dis[s] = 0;
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> pq;
        pq.emplace(0,s);

        while (!pq.empty()){
            auto [d,u] = pq.top();
            pq.pop();
            if (d>dis[u]) continue;

            for (auto& [cap,cost,f,rev,v]:adj[u]){
                if (cap && d+cost+h[u]-h[v]<dis[v]){
                    dis[v] = d+cost+h[u]-h[v];
                    pq.emplace(dis[v],v);
                }
            }
        }

        return dis[t]!=INF;     
    }

    ll dfs(int u,ll mf){
        if (u==t) return mf;
        ll sum = 0;
        int len = adj[u].size();
        vis[u] = true;

        for (int& i=cur[u];i<len;i++){
            auto& [cap,cost,f,rev,v] = adj[u][i];
            if (!vis[v] && cap && dis[u]+cost+h[u]-h[v]==dis[v]){
                ll f = dfs(v,min(cap,mf));
                cap -= f;
                mf -= f;
                sum += f;
                adj[v][rev][0] += f;
            }

            if (mf==0) break;
        }

        vis[u] = false;
        return sum;
    }

    void work(){
        mxf = cost = 0;
        spfa();
        while (dij()){
            fill(cur.begin()+1,cur.end(),0);
            fill(vis.begin()+1,vis.end(),false);
            ll f = dfs(s,INF);
            mxf += f;
            cost += f*(dis[t]-h[s]+h[t]);

            for (int i=1;i<=n;i++){
                if (dis[i]!=INF){
                    h[i] += dis[i];
                }
            } 
        }
    }
};

void solve(){
    int n,a,b,k;
    cin >> n >> a >> b >> k;

    int s = a+b+1;
    int t = a+b+2;
    int N = a+b+2;

    MCMF mc(N,s,t);
    for (int i=1;i<=a;i++){
        int p,c;
        cin >> p >> c;
        if (p==0) p = s;
        mc.add(p,i,c,0);
    }

    bool ok = true;
    for (int i=1;i<=b;i++){
        int p,c;
        cin >> p >> c;

        if (p==0){
            if (c<k) ok = false;
            mc.add(i+a,t,min(c,k),0);
        }
        else{
            mc.add(i+a,p+a,c,0);
        }
    }

    for (int i=1;i<=n;i++){
        int x,y,w;
        cin >> x >> y >> w;
        mc.add(x,y+a,1,-w);
    }

    if (!ok){
        cout << -1 << '\n';
        return;
    }

    mc.work();
    if (mc.adj[a+1][0][0]!=0){
        cout << -1 << '\n';
    }
    else{
        cout << -mc.cost << '\n';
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
