//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,k;
    cin >> n >> k;

    vector<ll> a(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }
    sort(a.begin()+1,a.end());
    for (int i=1;i<=n;i++){
        pre[i] = pre[i-1]+a[i];
    }

    if (k&1){
        ll mx = -INF;
        for (int i=k/2+1;i+(k+1)/2-1<=n;i++){
            ll cur = (ll)a[i]*k-(pre[k/2]+pre[i+(k+1)/2-1]-pre[i-1]);
            mx = max(mx,cur);
        }
        cout << pre[n]+mx << '\n';
    }
    else{
        ll suf = -INF;
        ll mx = -INF;
        for (int x=n-k/2;x>=k/2;x--){
            suf = max(suf,k/2*(ll)a[x+1]-pre[x+k/2]+pre[x]);
            ll cur = k/2*(ll)a[x]-pre[k/2-1]-a[x]+suf;
            mx = max(mx,cur);
        }
        cout << pre[n]+mx << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}