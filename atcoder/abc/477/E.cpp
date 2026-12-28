//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,q;
    cin >> n >> q;
    vector<ll> a(n<<1|1),b(n<<1|1),pre(n<<1|1),suf((n<<1|1)+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    	a[i+n] = a[i];
    }
    for (int i=1;i<=n;i++){
    	cin >> b[i];
    	b[i+n] = b[i];
    }
    for (int i=1;i<=n<<1;i++){
    	pre[i] = pre[i-1]+a[i-1];
    }
    for (int i=n<<1;i>=1;i--){
    	suf[i] = suf[i+1]+a[i];
    }

    auto ck = [&](int x){
    	return (x%n-1+n)%n+1;
    };

    vector<ll> dp(n+1,INF);
    {
    	ll mn = INF;
    	for (int i=n<<1;i>=1;i--){
    		mn = min(mn,pre[i]+b[i]);
    		dp[ck(i)] = min(dp[ck(i)],mn-pre[i]); 
	    }
    }
    {
    	ll mn = INF;
    	for (int i=1;i<=n<<1;i++){
    		mn = min(mn,suf[i]+b[i]);
    		dp[ck(i)] = min(dp[ck(i)],mn-suf[i]);
    	}
    }
    assert(*max_element(dp.begin()+1,dp.end())!=INF);
    while (q--){
    	int s,t;
    	cin >> s >> t;
    	if (s>t) swap(s,t);
    	ll ans;
    	if (t==n+1){
    		ans = dp[s];
    	}
    	else{
    		ans = min({dp[s]+dp[t],pre[t]-pre[s],pre[s+n]-pre[t]});
    	}
    	cout << ans << '\n';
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