//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,q;
    cin >> n >> q;

    vector<vector<int>> adj(n+1);
    for (int i=0;i<n-1;i++){
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    } 

    vector<int> fa(n+1,-1),depth(n+1);
    vector<vector<pair<int,int>>> D(n+1,vector<pair<int,int>>(3,{0,0}));
    vector<vector<pair<int,int>>> H(n+1,vector<pair<int,int>>(4,{0,0}));

    auto updateD = [&](int u,int pos,int val){
        if (val>D[u][2].first){
            D[u][2] = {val,pos};
        }
        for (int i=1;i>=0;i--){
            if (D[u][i+1]>D[u][i]) swap(D[u][i],D[u][i+1]);
        }
    };

    auto updateH = [&](int u,int pos,int val){
        if (val>H[u][3].first){
            H[u][3] = {val,pos};
        }
        for (int i=2;i>=0;i--){
            if (H[u][i+1]>H[u][i]) swap(H[u][i],H[u][i+1]);
        }
    };

    auto calD = [&](int u,const vector<int>& ban){
        int mxD = 0;
        for (const auto& [val,pos]:D[u]){
            if (find(ban.begin(),ban.end(),pos)==ban.end()){
                mxD = max(mxD,val);
            }
        }

        int mxH1=0,mxH2=0;
        for (const auto& [val,pos]:H[u]){
            if (find(ban.begin(),ban.end(),pos)==ban.end()){
                mxH2 = max(mxH2,val);
                if (mxH2>mxH1) swap(mxH1,mxH2);
            }
        }

        return max(mxD,mxH1+mxH2);
    };

    auto calH = [&](int u,const vector<int>& ban){
        int mxH = 0;
        for (const auto& [val,pos]:H[u]){
            if (find(ban.begin(),ban.end(),pos)==ban.end()){
                mxH = max(mxH,val);
            }
        }
        return mxH;
    };

    function<void(int)> dfs = [&](int u){
        for (auto& v:adj[u]){
            if (v==fa[u]) continue;
            fa[v] = u;
            depth[v] = depth[u]+1;
            dfs(v);
            updateD(u,v,calD(v,{}));
            updateH(u,v,H[v][0].first+1);
        }
    };
    dfs(1);

    function<void(int)> dfs2 = [&](int u){
        for (auto& v:adj[u]){
            if (v==fa[u]) continue;
            updateD(v,u,calD(u,{v}));
            updateH(v,u,calH(u,{v})+1);
            dfs2(v);
        }
    };
    dfs2(1);

    vector<int> pre(n+1);
    function<void(int)> dfs3 = [&](int u){
        for (auto& v:adj[u]){
            if (v==fa[u]) continue;
            pre[v] = pre[u]+calD(u,{v,fa[u]});
            dfs3(v);
        }
    };
    dfs3(1);

    vector<vector<int>> next(21,vector<int>(n+1,-1));
    for (int i=1;i<=n;i++){
        next[0][i] = fa[i];
    }

    for (int k=1;k<=20;k++){
        for (int i=1;i<=n;i++){
            if (next[k-1][i]==-1) continue;
            next[k][i] = next[k-1][next[k-1][i]];
        }
    }

    auto getlca = [&](int u,int v)->vector<int>{
        if (u==v) return {-1,-1,u};
        if (depth[u]>depth[v]){
            int diff = depth[u]-depth[v]-1;
            for (int k=20;k>=0;k--){
                if (diff>>k&1){
                    u = next[k][u];
                }
            }

            if (fa[u]==v) return {u,-1,v};
            else u = fa[u];
        }
        else if (depth[v]>depth[u]){
            int diff = depth[v]-depth[u]-1;
            for (int k=20;k>=0;k--){
                if (diff>>k&1){
                    v = next[k][v];
                }
            }

            if (fa[v]==u) return {-1,v,u};
            else v = fa[v];
        }

        for (int k=20;k>=0;k--){
            if (next[k][u]!=-1 && next[k][v]!=-1 && next[k][u]!=next[k][v]){
                u = next[k][u];
                v = next[k][v];
            }
        }

        return {u,v,fa[u]};
    };

    while (q--){
        int a,b;
        cin >> a >> b;

        auto vec = getlca(a,b);
        int ra = vec[0];
        int rb = vec[1];
        int t = vec[2];

        int res = 0;
        if (ra!=-1){
            res += pre[a]-pre[ra];
        }
        if (rb!=-1){
            res += pre[b]-pre[rb];
        }

        if (t!=a){
            res += calD(a,{fa[a]});
        } 
        if (t!=b){
            res += calD(b,{fa[b]});
        }
        res += calD(t,{ra,rb});

        cout << res << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    