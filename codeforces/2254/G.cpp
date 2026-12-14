//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n;
    cin >> n;

    vector<ll> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    vector<vector<int>> adj(n+1);
    for (int i=2;i<=n;i++){
        int p;
        cin >> p;
        adj[p].push_back(i);
    }

    int leaf = 0;
    for (int i=1;i<=n;i++){
        if (adj[i].empty()){
            leaf++;
        }
    }

    vector<ll> b;
    vector<multiset<ll>> st(n+1);
    ll sum = 0;

    function<void(int)> dfs = [&](int u){
        for (auto& v:adj[u]){
            dfs(v);
            if (st[v].size()>st[u].size()){
                swap(st[u],st[v]);
            }

            for (auto& val:st[v]){
                st[u].insert(val);
            }
            st[v].clear();
        }

        if (st[u].empty()){
            st[u].insert(a[u]);   
            sum += a[u];
        }
        else{
            ll x = *st[u].begin();
            st[u].erase(st[u].begin());
            st[u].insert(max(x,a[u]));
            sum -= x;
            sum += max(x,a[u]);
            b.push_back(min(x,a[u]));
        }   
    };
    dfs(1);

    vector<ll> res(n+1,-1);
    res[leaf] = sum;
    int tot = 0;
    sort(b.rbegin(),b.rend());

    for (int i=leaf+1;i<=n;i++){
        sum += b[tot++];
        res[i] = sum;
    }

    for (int i=1;i<=n;i++){
        cout << res[i] << ' '; 
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    