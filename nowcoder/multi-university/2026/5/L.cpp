#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define LL long long
#define endl '\n'

const ll INF = 9e18;

void solve() {
    int n,m;
    cin >> n >> m;

    vector<vector<ll>> a(n+1,vector<ll>(m+1,INF));
    ll sum = 0;
    for (int i=1;i<=n;i++){
        for (int j=1;j<=m;j++){
            cin >> a[i][j];
            sum += a[i][j];
        }
    }

    if (a[1][1]!=a[n][m]){
        cout << -1 << '\n';
        return;
    }

    if (n==1 || m==1){
        ll minn = INF;
        ll mx = -INF;
        for (int i=1;i<=n;i++){
            for (int j=1;j<=m;j++){
                mx = max(mx,a[i][j]);
                minn = min(minn,a[i][j]);
            }
        }
        if (mx!=minn){
            cout << -1 << '\n';
        }
        else{
            cout << 0 << '\n';
        }
        return;
    }

    ll p = sum-(ll)n*m*a[1][1];
    ll q = (ll)n*m-n-m+1;
    if (p%q!=0){
        cout << -1 << '\n';
        return;
    }
    
    ll k = p/q;
    ll final = a[1][1]+k;

    auto need = [&](int i,int j){
        return final-a[i][j];
    };

    vector<vector<array<ll,2>>> out(n+1,vector<array<ll,2>>(m+1,{0,0}));
    for (int j=1;j<=m;j++){
        for (int i=2;i<=n;i++){
            if (need(i,j)-out[i][j-1][1]<0){
                cout << -1 << '\n';
                return;
            }
            out[i-1][j][0] = need(i,j)-out[i][j-1][1];
        }
        for (int i=1;i<=n;i++){
            out[i][j][1] = need(i,j)-out[i][j][0];
            if (out[i][j][1]<0){
                cout << -1 << '\n';
                return;
            }
        }
    }

    cout << k << '\n';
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