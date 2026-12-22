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
    vector<array<ll,2>> dp(n+1,{INF,INF});
    dp[0][0] = 0;
   	for (int i=1;i<=n;i++){
   		if (dp[i-1][0]!=INF) dp[i][0] = min(dp[i][0],dp[i-1][0]+(i-1==0?0:abs(a[i]-a[i-1])));
   		if (dp[i-1][1]!=INF) dp[i][0] = min(dp[i][0],dp[i-1][1]+abs(a[i]-a[i-2]));
   		if (i-2>=0 && dp[i-2][0]!=INF) dp[i][1] = min(dp[i][1],dp[i-2][0]+abs(a[i]-a[i-1])+(i-2==0?0:abs(a[i]-a[i-2])));
   		if (i-2>=0 && dp[i-2][1]!=INF) dp[i][1] = min(dp[i][1],dp[i-2][1]+abs(a[i]-a[i-1])+abs(a[i]-a[i-3]));
   	}
   	ll res = min(dp[n][0],dp[n][1]);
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