//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> a(n+1);
    vector<ll> pre(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        pre[i] = pre[i-1]+a[i];
    }

    ll res = 0;

    if (k<=n-k+1){
        res += pre[n-k+1]-pre[k-1];

        int i = n-k+2;
        int j = k-1;
        while (i<=n){
            res += max(a[i],a[j]);
            i++,j--;
        }
    }
    else{
        int i = k;
        int j = n-k+1;
        while (i<=n){
            res += max(a[i],a[j]);
            i++,j--;
        }
    }
    
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    