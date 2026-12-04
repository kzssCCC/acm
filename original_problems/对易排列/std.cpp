#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int MOD = 998244353;

void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
        cin >> p[i];
    }

    vector<bool> vis(n+1,false);
    vector<int> cir(n+1);

    for (int i=1;i<=n;i++){
        if (vis[i]) continue;
        int len = 0;
        int j = i;
        while (!vis[j]){
            vis[j] = true;
            len++;
            j = p[j];
        }
        cir[len]++;
    }

    vector<ll> g(k+1);
    g[0] = 1;

    for (int len=1;len<=n;len++){
        if (cir[len]==0) continue;

        int m = cir[len];
        vector<vector<ll>> dp(m+1,vector<ll>(k+1));
        for (int j=0;j<=k;j++){
            dp[0][j] = g[j];
        }

        for (int i=1;i<=m;i++){
            for (int j=0;j<=k;j++){
                dp[i][j] = (dp[i][j]+dp[i-1][j])%MOD;
                
                if (len%2==0 && j>=len/2){
                    dp[i][j] = (dp[i][j]+dp[i-1][j-len/2])%MOD;
                }

                if (i-2>=0 && j>=len){
                    dp[i][j] = (dp[i][j]+(ll)(i-1)*len%MOD*dp[i-2][j-len]%MOD)%MOD;
                }
            }
        }

        for (int j=0;j<=k;j++){
            g[j] = dp[m][j];
        }
    }

    cout << g[k] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
