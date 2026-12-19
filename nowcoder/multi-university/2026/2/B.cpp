//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    int s = 0;
    for (int i=1;i<=n;i++){
        cin >> a[i];
        s^=a[i];
    }

    vector<int> f(31);
    auto insert = [&](int x){
        for (int i=30;i>=0;i--){
            if (x>>i&1){
                if (f[i]==0){
                    f[i] = x;
                    break;
                }
                x^=f[i];
            }
        }
    };

    int m = ((1<<30)-1)^s;
    for (int i=1;i<=n;i++){
        insert(a[i]&m);
    }

    int mx = 0;
    for (int i=30;i>=0;i--){
        mx = max(mx,mx^f[i]);
    }

    cout << s+2*mx << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    