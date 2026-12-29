#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

const vector<pair<int,int>> dir = {{0,1},{1,0},{1,-1},{0,-1},{-1,0},{-1,1}};

void solve() {
    int n;
    cin >> n;
    vector<int> p(1),sz(1),ctr(1);
    
    auto find = [&](int u){
        int v = u;
        while (p[v]!=v) v = p[v];
        while (u!=v){
            int next = p[u];
            p[u] = v;
            u = next;
        }
        return v;
    };

    auto unite = [&](int u,int v){
        u = find(u), v = find(v);
        if (u==v) return;
        if (sz[u]>sz[v]){
            sz[u] += sz[v];
            ctr[u] += ctr[v];
            p[v] = u;
        }
        else{
            sz[v] += sz[u];
            ctr[v] += ctr[u];
            p[u] = v;
        }
    };

    map<pair<int,int>,int> mp;
    int tot = 1;
    while (n--){
        int op,x,y;
        cin >> op >> x >> y;
        if (op==1){
            mp[{x,y}] = tot;
            p.push_back(tot);
            sz.push_back(1);
            ctr.push_back(0);
            int cur = 0;        
            for (auto& [dx,dy]:dir){
                int nx = x+dx;
                int ny = y+dy;
                auto it = mp.find({nx,ny});
                if (it==mp.end()){
                    cur++;
                    continue;
                }
                int id = it->second;
                ctr[find(id)]--;
                unite(id,tot);
            }
            ctr[find(tot)] += cur;
            tot++;
        }
        else{
            cout << ctr[find(mp[{x,y}])] << '\n';
        }
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -O2 -o out && ./out < in.txt