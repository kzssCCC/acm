//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = 998244353;

void solve(){
    int n;
    cin >> n;
    
    vector<int> p(n);
    for (int i=0;i<n;i++){
        cin >> p[i];
    }

    bool f = false;
    vector<int> pre(n);
    for (int i=0;i<n;i++){
        for (int j=i+1;j<n;j++){
            if (p[i]>p[j]){
                pre[j] |= pre[i];
                pre[j] |= 1<<i;
                f = true;
            }
        }
    }

    if (!f){
        ll res = 1;
        for (int i=2;i<=n;i++){
            res = res*i%MOD;
        }
        cout << res << '\n';
        return;
    }

    vector<ll> dp(1<<n);
    dp[0] = 1;
    for (int u=0;u<1<<n;u++){
        for (int i=0;i<n;i++){
            if ((pre[i]|u)==u && (u>>i&1)==0){
                dp[u|(1<<i)] = (dp[u|(1<<i)]+dp[u])%MOD;
            }
        }
    }

    cout << 2*dp[(1<<n)-1]%MOD << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    