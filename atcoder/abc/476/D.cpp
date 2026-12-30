//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m; ll K,X,Y;
    cin >> n >> m >> K >> X >> Y;
    vector<ll> a(n+1),pre(n+1),b(m+1),prend(m+1),prerem(m+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    for (int i=1;i<=m;i++){
    	cin >> b[i];
    }
    sort(a.begin()+1,a.end());
    sort(b.begin()+1,b.end());
    for (int i=1;i<=n;i++){
    	pre[i] = pre[i-1]+a[i];
    }
    for (int i=1;i<=m;i++){
    	prend[i] = prend[i-1]+(b[i]+K-1)/K;
    	prerem[i] = prerem[i-1]+((b[i]+K-1)/K*K-b[i]);
    }
    ll res = 0;
    for (int t=0;t<=m;t++){
    	if (prend[t]>Y) break;
    	ll cur = t;
    	ll rem = X+K*(Y-prend[t])+prerem[t];
    	cur += upper_bound(pre.begin()+1,pre.end(),rem)-pre.begin()-1;
    	res = max(res,cur);
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}