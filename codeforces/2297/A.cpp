//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,x;
    cin >> n >> x;
    vector<ll> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }

   	vector<ll> b(1);
    for (int i=1;i<=n;i++){
    	b.push_back(a[i]);
    	ll mx = -INF;
    	for (int j=1;j<=i+1;j++){
    		auto c = b;
    		c.insert(c.begin()+j,x);
    		ll cur = 0;
    		for (int k=1;k<=i+1;k++){
 				c[k] = max(c[k-1],c[k]);
 				cur += c[k];
    		}
    		mx = max(mx,cur);
    	}
    	cout << mx << " \n"[i==n];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}