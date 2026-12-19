#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define endl '\n'
#define LL long long
using i128 = __int128;

const int MOD = 998244353;

void solve() {
    int n;
    ll x;
    cin >> n >> x;

    vector<ll> a(n+1);
    i128 cnt = 0;
    ll sum = 0;
    for (int i=1;i<=n;i++){
        cin >> a[i];
        sum = (sum+a[i]%MOD)%MOD;
        cnt += a[i]/x;
        a[i]%=x;
    }

    if (x==1){
        cout << sum << '\n';
        return;
    }

    sort(a.begin()+1,a.end(),greater<>());
    for (int i=1;i<=n;i++){
        if (a[i]==0) break;
        ll need = x-a[i]-1;
        if (cnt>=need){
            cnt -= need;
            a[i] = 0;
        }
        else{
            a[i] += cnt;
            cnt = 0;
        }
    }

    ll res = 0;
    for (int i=1;i<=n;i++){
        res = (res+a[i])%MOD;
    }

    if (cnt){
        res = (res+cnt%(x-1)%MOD)%MOD;
    }

    cout << res << '\n';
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