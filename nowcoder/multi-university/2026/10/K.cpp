//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n;
    cin >> n;

    int N = 3*n;
    vector<vector<ll>> a(N,vector<ll>(N));
    for (int i=0;i<N;i++){
        for (int j=0;j<N;j++){
            cin >> a[i][j];
        }
    }   

    vector<ll> dp(1<<N,-INF);
    dp[0] = 0;  
    int mask = (1<<N)-1;

    auto cal = [&](int i,int j,int k){
        return a[i][j]+a[j][k]+a[k][i];
    };

    for (int u=0;u<1<<N;u++){
        if (__builtin_popcount(u)%3 || dp[u]==-INF) continue;
        int i = 31-__builtin_clz(u^mask);      
        for (int j=i-1;j>=0;j--){
            if (u>>j&1) continue;
            for (int k=j-1;k>=0;k--){
                if (u>>k&1) continue;
                int nu = u|(1<<i)|(1<<j)|(1<<k);
                dp[nu] = max(dp[nu],dp[u]+cal(i,j,k));
            }
        }
    }

    cout << dp.back() << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    