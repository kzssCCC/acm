//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct dinic{
    int n,s,t;
    ll mxf;
    const ll INF = 9e18;
    vector<int> cur,depth;
    vector<vector<array<ll,4>>> adj;

    dinic(int _n,int _s,int _t){
        n = _n;
        s = _s;
        t = _t;
        cur.resize(n+1);
        depth.resize(n+1);
        adj.resize(n+1);
    }

    void add(int u,int v,ll cap){
        adj[u].push_back({cap,0,(int)adj[v].size(),v});
        adj[v].push_back({0,1,(int)adj[u].size()-1,u});
    }

    bool bfs(){
        fill(depth.begin()+1,depth.end(),-1);
        depth[s] = 0;
        queue<int> q;
        q.push(s);

        while (!q.empty()){
            int u = q.front();
            q.pop();

            for (auto& [cap,flag,rev,v]:adj[u]){
                if (cap && depth[v]==-1){
                    depth[v] = depth[u]+1;
                    q.push(v);
                }
            }
        }

        return depth[t]!=-1;
    }

    ll dfs(int u,ll mf){
        if (u==t) return mf;
        int len = adj[u].size();
        ll sum = 0;

        for (int& i=cur[u];i<len;i++){
            auto& [cap,flag,rev,v] = adj[u][i];
            if (cap && depth[v]==depth[u]+1){
                ll f = dfs(v,min(cap,mf));
                cap -= f;
                mf -= f;
                sum += f;
                adj[v][rev][0] += f; 
            }
            if (mf==0) break;
        }

        if (sum==0) depth[u] = -1;
        return sum;
    }

    void work(){
        mxf = 0;
        while (bfs()){
            fill(cur.begin(),cur.end(),0);
            mxf += dfs(s,INF);
        }
    }
};


struct info{
    int w,line,L,R;
    info(int w,int line,int L,int R):w(w),line(line),L(L),R(R){}
};

const ll INF = 9e18;

void solve(){
    int n,m;
    cin >> n >> m;

    ll res = 0;
    vector<string> S(n+1);
    for (int i=1;i<=n;i++){
        cin >> S[i];
        for (auto& ch:S[i]){
            if (ch=='+') res++;
            else if (ch=='-') res--;
        }

        S[i] = ' '+S[i];
    }

    vector<info> a;
    for (int i=1;i<=n;i++){
        int l = 1;
        while (l<=m){
            if (S[i][l]=='#'){
                l++;
                continue;
            }

            int w = S[i][l]=='+'?-1:1;
            int r = l+1;
            while (r<=m && S[i][r]!='#'){
                w += S[i][r]=='+'?-1:1;
                r++;
            }

            a.emplace_back(w,i,l,r-1);
            l = r;    
        }
    }

    int len = a.size();
    int s = len+1;
    int t = len+2;
    int N = len+2;
    dinic dn(N,s,t);

    for (int i=0;i<len;i++){
        if (a[i].w>=0){
            dn.add(s,i+1,a[i].w);
            res += a[i].w;
        }
        else{
            dn.add(i+1,t,-a[i].w);
        }

        for (int j=0;j<len;j++){
            if (j!=i && a[i].line+1==a[j].line && max(a[i].L,a[j].L)<=min(a[i].R,a[j].R)){
                dn.add(i+1,j+1,INF);
            }
        }
    }

    dn.work();
    cout << res-dn.mxf << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    