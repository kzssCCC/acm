//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,m;
    cin >> n >> m;
    vector<ll> a(n);
    for (int i=0;i<n;i++){
    	cin >> a[i];
    }
    ll S = accumulate(a.begin(),a.end(),0ll);
    ll V = S/m;
    ll res = 0;
    for (int i=0;i<n;i++){
    	res += (a[i]-1)/V;
    	a[i] %= V;
    }
    vector<pair<ll,ll>> dp(1<<n,{INF,INF});
    dp[0] = {0,0};
    for (int u=0;u<1<<n;u++){
    	auto& [cnt,use] = dp[u];
    	for (int i=0;i<n;i++){
    		if (u>>i&1) continue;
    		int v = u|(1<<i);
    		auto ncnt = cnt;
    		auto nuse = use+a[i];
    		if (nuse>V){
    			ncnt++;
    			nuse -= V;
    		}
    		if (nuse==V) nuse = 0;
    		pair<ll,ll> pr = {ncnt,nuse};
    		if (pr<dp[v]) dp[v] = pr;
    	}
    }
   	res += dp[(1<<n)-1].first;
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