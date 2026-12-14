//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    vector<ll> a(3);
    cin >> a[0] >> a[1] >> a[2];
    sort(a.begin(),a.end());

    cout << min(a[1],a[2]-a[0]) << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    