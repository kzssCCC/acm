//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n;
    cin >> n;
    vector<ll> a(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	pre[i] = pre[i-1]+a[i];
    }
    multiset<ll> st1,st2(pre.begin()+1,pre.end());
    ll res = max(0ll,*st2.rbegin())-min(0ll,*st2.begin())+1;
    for (int i=1;i<=n;i++){
    	ll minn = 0, mx = 0;
    	ll delta = -a[i]-a[i];
    	if (!st1.empty()){
    		minn = min(minn,*st1.begin());
    		mx = max(mx,*st1.rbegin());
    	}
    	if (!st2.empty()){
    		minn = min(minn,delta+*st2.begin());
    		mx = max(mx,delta+*st2.rbegin());
    	}
    	res = max(res,mx-minn+1);
    	st1.insert(pre[i]);
    	st2.extract(pre[i]);
    }
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}