#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long

const int MOD = 998244353;

void solve() {
    int n,m;
    cin >> n >> m;

    vector<int> a(m+1);
    for (int i=1;i<=m;i++){
        cin >> a[i];
    }

    if (*max_element(a.begin()+1,a.end())>2*n){
        cout << 0 << '\n';
        return;
    }

    vector<ll> dp(n+1);
    dp[0] = 1;
    vector<bool> vis(2*n+1,false);
    for (int i=1;i<=m;i++){
        vis[a[i]] = true;
    }

    for (int i=1;i<=2*n;i++){
        vector<ll> ndp(n+1);
        for (int j=0;j<=n;j++){
            if (dp[j]==0) continue;
            if (j+1<=n){
                ndp[j+1] = (ndp[j+1]+dp[j])%MOD;
            }
            if (!vis[i] && j-1>=0){
                ndp[j-1] = (ndp[j-1]+dp[j])%MOD;  
            }
        }
        dp = ndp;
    }

    cout << dp[0] << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}

// g++ template.cpp -o out && ./out < in.txt