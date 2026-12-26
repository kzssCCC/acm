//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> a(n+1),b(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i] >> b[i];
    } 

    vector<vector<ll>> dp(k+1,vector<ll>(2,-INF));
    dp[0][0] = 0;
    for (int i=1;i<=n;i++){
        vector<vector<ll>> ndp(k+1,vector<ll>(2,-INF));
        for (int j=0;j<=k;j++){
            ndp[j][1] = max(ndp[j][1],dp[j][1]+b[i]);
            ndp[j][0] = max(ndp[j][1],max(dp[j][0],dp[j][1])+a[i]);
            if (j-1>=0){
                ndp[j][1] = max(ndp[j][1],dp[j-1][0]+b[i]);
            }
        }
        dp = ndp;
    }

    ll res = -INF;
    for (int j=0;j<=k;j++){
        for (int op=0;op<=1;op++){
            res = max(res,dp[j][op]);
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    