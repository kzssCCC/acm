//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,q;
    cin >> n >> q;
    vector<ll> a(n+1),pre(n+1),len(n+1),val(n+1),prelen(n+1),preval(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	pre[i] = pre[i-1]+a[i];
    	len[i] = i;
    	prelen[i] = prelen[i-1]+len[i];
    	val[i] = pre[i];
    	preval[i] = preval[i-1]+val[i];
    }

    auto id = [&](ll x){
    	return lower_bound(prelen.begin()+1,prelen.end(),x)-prelen.begin();
    };

    while (q--){
    	ll l,r;
    	cin >> l >> r;
    	int i1 = id(l);
    	int i2 = id(r);
    	if (i1==i2){
    		cout << pre[r-prelen[i1-1]]-pre[l-1-prelen[i1-1]] << "\n";
    		continue;
    	}
    	ll res = preval[i2-1]-preval[i1];
    	res += pre[i1]-pre[l-1-prelen[i1-1]];
    	res += pre[r-prelen[i2-1]];
    	cout << res << "\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}