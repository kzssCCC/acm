//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MAXN = 1e6;

class dsu{
public:
    int n,cnt_cc;
    vector<int> p,sz;
    
    dsu(int _n){
        n = _n;
        cnt_cc = n;
        p = vector<int>(n+1);
        for (int i=1;i<=n;i++){
            p[i] = i;
        }
        
        sz = vector<int>(n+1,1);
    }
    
    int find(int x){
        int root = x;
        while (p[root]!=root) root = p[root];
        
        while (x!=root){
            int next = p[x];
            p[x] = root;
            x = next;
        }
        
        return root;
    }
    
    void unite(int a,int b){
        a = find(a);
        b = find(b);
        
        if (a==b) return;
        
        if (sz[a]>=sz[b]){
            sz[a] += sz[b];
            p[b] = a;
        }
        else{
            sz[b] += sz[a];
            p[a] = b;
        }
        
        cnt_cc--;
    }
};

void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    vector<vector<int>> idx(MAXN+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        idx[a[i]].push_back(i);
    }

    vector<array<int,3>> eds;
    for (int d=1;d<=MAXN;d++){
        int last = -1;
        for (int i=d;i<=MAXN;i+=d){
            if (!idx[i].empty()){
                last = idx[i][0];
            }
        }

        for (int i=d;i<=MAXN;i+=d){
            for (auto& v:idx[i]){
                eds.push_back({d,v,last});
            }
        }
    }

    sort(eds.rbegin(),eds.rend());
    dsu ds(n);
    ll res = 0;

    for (auto& [w,u,v]:eds){
        if (ds.find(u)!=ds.find(v)){
            res += w;
            ds.unite(u,v);
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    