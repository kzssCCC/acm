#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

struct DSU{
    int n;
    vector<int> p,sz;

    DSU(int _n){
        n = _n;
        p.assign(n+1,0);
        sz.assign(n+1,1);
        iota(p.begin()+1,p.end(),1);
    }

    int find(int u){
        int v = u;
        while (p[v]!=v) v = p[v];
        while (u!=v){
            int next = p[u];
            p[u] = v;
            u = next;
        }
        return v;
    }

    void unite(int x,int y){
        x = find(x), y = find(y);
        if (x==y) return;
        if (sz[x]>sz[y]){
            sz[x] += sz[y];
            p[y] = x;
        }
        else{
            sz[y] += sz[x];
            p[x] = y;
        }
    }
};

void solve() {
    int n;
    cin >> n;
    map<int,int> mp;
    DSU ds(n);
    vector<pair<int,int>> a(n+1);
    for (int i=1;i<=n;i++){
        int x,y;
        cin >> x >> y;
        a[i] = {x,y};
        {
            auto it = mp.find(x);
            if (it==mp.end()){
                mp[x] = i;
            }
            else{
                ds.unite(i,mp[x]);
            }
        }
        {
            auto it = mp.find(y);
            if (it==mp.end()){
                mp[y] = i;
            }
            else{
                ds.unite(i,mp[y]);
            }
        }
    }

    int mx = 0;
    for (int i=1;i<=n;i++){
        mx = max(mx,ds.sz[ds.find(i)]);
    }
    cout << mx << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -O2 -o out && ./out < in.txt