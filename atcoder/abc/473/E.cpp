//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> a(n+1);
    vector<ll> pre(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        pre[i] = pre[i-1]+a[i];
    }

    map<int,int> mp;
    mp[0] = 0;
    int mx = 0;

    for (int i=1;i<=n;i++){
        int cur = mx;
        if (mp.count(pre[i]%k)){
            cur = max(cur,mp[pre[i]%k]+1);
        }

        mx = max(mx,cur);
        if (!mp.count(pre[i]%k) || mp[pre[i]%k]<cur){
            mp[pre[i]%k] = cur;
        }
    }

    cout << mx << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}
    