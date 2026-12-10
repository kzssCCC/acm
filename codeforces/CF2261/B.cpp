//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+2);
    int res = 0;
    for (int i=1;i<=n;i++){
        cin >> a[i];
        res |= a[i];
    }

    a[0] = a[n+1] = 0;

    for (int i=1;i<=n;i++){
        int B = 31-__builtin_clz(a[i]^max({a[i],a[i-1],a[i+1]}));
        res |= (1<<B)-1;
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
    