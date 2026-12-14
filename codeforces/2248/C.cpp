//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n;
    cin >> n;

    vector<int> a(2*n+1),L(n+1,1e9),R(n+1,-1e9);
    for (int i=1;i<=2*n;i++){
        cin >> a[i];
        L[a[i]] = min(L[a[i]],i);
        R[a[i]] = max(R[a[i]],i); 
    }

    vector<ll> dp(2*n+1);
    for (int i=1;i<=2*n;i++){
        if (i==R[a[i]]){
            dp[i] = max(dp[i],dp[L[a[i]]-1]+(ll)(R[a[i]]-L[a[i]]+1)*(R[a[i]]-L[a[i]]+1));
        }
        dp[i] = max(dp[i],dp[i-1]+1);
    }
    cout << dp[2*n] << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    