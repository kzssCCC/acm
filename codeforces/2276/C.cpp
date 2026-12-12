//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;

    vector<int> a(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        pre[i] = (pre[i-1]+a[i]%k)%k;
    }

    vector<vector<int>> vec(k);
    vec[0].push_back(0);

    ll res = 0;
    for (int i=1;i<=n;i++){
        int pos = lower_bound(vec[pre[i]].begin(),vec[pre[i]].end(),i-k)-vec[pre[i]].begin();
        res += pos;
        vec[pre[i]].push_back(i);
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
    