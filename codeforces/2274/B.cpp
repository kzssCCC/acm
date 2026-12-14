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

    ll mx=0,minn=0;
    ll res = -INF;
    for (int i=1;i<=n;i++){
        res = max({res,a[i]+mx,a[i]-minn});
        mx = max({a[i],a[i]+2*mx,a[i]+mx});
        minn = min({a[i],a[i]+2*minn,a[i]+minn});
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    