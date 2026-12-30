//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,m;
    cin >> n >> m;
    vector<ll> a(n+1),b(m+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    for (int i=1;i<=m;i++){
    	cin >> b[i];
    }
    sort(a.begin()+1,a.end(),greater<>());
    sort(b.begin()+1,b.end(),greater<>());
    vector<ll> prea(n+1),preb(m+1);
   	for (int i=1;i<=n;i++){
   		prea[i] = prea[i-1]+a[i];
   	}
   	for (int i=1;i<=m;i++){
   		preb[i] = preb[i-1]+b[i];
   	}
    ll res = -INF;
    for (int i=1;i<=min(n,m);i++){
    	ll cur = 2*prea[i]+2*preb[i]-min(a[i],b[i]);
    	res = max(res,cur);
    }
    for (int i=2;i<=n && i-1<=m;i++){
    	ll cur = 2*prea[i]-a[i]+2*preb[i-1];
    	res = max(res,cur);
    }
    for (int i=2;i<=m && i-1<=n;i++){
    	ll cur = 2*preb[i]-b[i]+2*prea[i-1];
    	res = max(res,cur);
    }
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}