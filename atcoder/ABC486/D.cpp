//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n;
    cin >> n;

    vector<ll> L(n+1),P(n+1);
    for (int i=1;i<=n;i++){
        cin >> L[i] >> P[i];
    }

    vector<ll> dp(n+1,INF);
    dp[1] = 0;
    for (int i=1;i<=n-1;i++){
        for (int j=n;j>=1;j--){
            if (dp[j]==INF) continue;
            if (j+1<=n && j>=L[i]){
                dp[j+1] = min(dp[j+1],dp[j]+P[i]);
            }
        }
    }

    ll res = INF;
    for (int j=L[n];j<=n;j++){
        if (dp[j]!=INF) res = min(res,dp[j]+P[n]);
    }
    cout << (res==INF?-1:res) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}