//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,m;
    cin >> n >> m;
    n--;
    vector<ll> a(n+2);
    for (int i=1;i<=n+1;i++){
        cin >> a[i];
    } 
    vector<ll> b(n+1),c(n+1);
    for (int i=1;i<=n;i++){
        cin >> b[i];
        c[i] = (b[i]-(a[i]+a[i+1])%m+m)%m;
    }

    int base = n&1?-1:0;
    vector<ll> p(n+1);
    p[1] = c[1];
    for (int i=2;i<=n;i++){
        p[i] = (c[i]-p[i-1]+m)%m;
    }

    ll sum = accumulate(p.begin()+1,p.end(),0ll);
    ll minn = INF;

    vector<pair<int,int>> ev;
    for (int i=1;i<=n;i++){
        if (i&1 && p[i]<m-1){
            ev.emplace_back(p[i],m);
        }
        if (i%2==0 && p[i]>0){
            ev.emplace_back(m-p[i]-1,-m);
        }
    }
    ev.emplace_back(m-1,0);
    sort(ev.begin(),ev.end());
    int len = ev.size();
    ll cur = sum;
    int t = 0;
    
    for (int i=0;i<len;i++){
        minn = min(minn,t+cur);
        int pos = ev[i].first;
        while (i<len && ev[i].first==pos){
            cur += ev[i].second;
            i++;
        }
        i--;
        cur += base*(ev[i].first+1-t);
        t = ev[i].first+1;
    }

    cout << minn << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    