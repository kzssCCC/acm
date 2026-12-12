//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll N = 2e16;

void solve(){
    int n;
    cin >> n;
    vector<int> A(n); vector<ll> B(n);
    for (int i=0;i<n;i++){
        cin >> A[i] >> B[i];
    }

    vector<ll> lcm(1<<n),sum(1<<n);
    for (int u=0;u<1<<n;u++){
        int len = __builtin_popcount(u);
        if (len==0){
            lcm[u] = N+1;
            continue;
        }
        vector<int> wait;
        for (int i=0;i<n;i++){
            if (u>>i&1){
                wait.push_back(i);
                sum[u] += B[i];
            } 
        }

        ll L = A[wait[0]];
        bool ok = true;
        for (int i=1;i<len;i++){
            L /= __gcd(L,(ll)A[wait[i]]);
            if (L>(N+A[wait[i]]-1)/A[wait[i]]){
                ok = false;
                lcm[u] = N+1;
                break;
            }
            L *= A[wait[i]];
        }
        if (ok) lcm[u] = L;
    }

    auto check = [&](ll V){
        vector<ll> dp(1<<n);
        for (int u=0;u<1<<n;u++){
            dp[u] = lcm[u]>V?0:(__builtin_popcount(u)&1?1:-1)*(V/lcm[u]);     
        }
        for (int i=0;i<n;i++){
            for (int u=0;u<1<<n;u++){
                if (u>>i&1) dp[u] += dp[u^(1<<i)];
            }
        }
        for (int u=0;u<1<<n;u++){
            if (sum[u]>dp[u]) return false;
        }
        return true;
    };

    ll l = 1, r = N;
    while (l<=r){
        ll mid = l+r >> 1;
        if (check(mid)) r = mid-1;
        else l = mid+1;
    }

    cout << l << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}