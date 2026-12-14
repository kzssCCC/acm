//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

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

    vector<ll> a(n+1),diff(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        diff[i] = a[i]-a[i-1];
    }

    dsu ds(n);
    for (int i=3;i<=n;i++){
        if (abs(diff[i-1])%2==abs(diff[i])%2){
            ds.unite(i-1,i);
        }
    }

    map<int,vector<ll>> mp;
    for (int i=1;i<=n;i++){
        mp[ds.find(i)].push_back(diff[i]);
    }   

    for (auto& [rt,vec]:mp){
        sort(vec.begin(),vec.end());
    } 

    map<int,int> len;
    for (int i=1;i<=n;i++){
        diff[i] = mp[ds.find(i)][len[ds.find(i)]++];
    }   

    for (int i=1;i<=n;i++){
        diff[i] += diff[i-1];
        cout << diff[i] << ' ';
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
    