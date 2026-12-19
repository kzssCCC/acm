//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

int del(int u,int i){
    int low = u&((1<<i)-1);
    int up = u>>i+1<<i;
    return up|low;
}

void solve(){
    int n,m;
    cin >> n >> m;

    vector<vector<int>> d(n,vector<int>(m));
    vector<int> a(n);
    for (int i=0;i<n;i++){
        for (int j=0;j<m;j++){
            cin >> d[i][j];
        }

        string s;
        cin >> s;
        for (int j=0;j<m;j++){
            if (s[j]=='A'){
                a[i] |= 1<<j;
            }
        }
    }

    vector<vector<ll>> cost(m,vector<ll>(1<<m-1));
    for (int j=0;j<m;j++){
        for (int i=0;i<n;i++){
            cost[j][del(a[i],j)] += d[i][j];
        }
        for (int i=0;i<m-1;i++){
            for (int mask=0;mask<1<<m-1;mask++){
                if (mask>>i&1^1){
                    cost[j][mask] += cost[j][mask|(1<<i)]; 
                }
            }
        }
    }

    vector<ll> dp(1<<m,INF);
    dp[0] = 0;
    for (int u=0;u<1<<m;u++){
        if (dp[u]==INF) continue;
        for (int j=0;j<m;j++){
            if (u>>j&1) continue;
            dp[u|(1<<j)] = min(dp[u|(1<<j)],dp[u]+cost[j][del(u,j)]);
        }
    }

    cout << dp[(1<<m)-1] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    