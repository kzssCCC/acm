//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int m,r,c;
    cin >> m >> r >> c;

    if (c<=m){
        cout << 1 << '\n';
        return;
    }

    int d = (c-m+m+r-1)/(m+r);
    double res = (m+m*d)*1.0/(m+(m+r)*d);
    res = max(res,(m+m*(d-1))*1.0/c);
    cout << fixed << setprecision(12) << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    