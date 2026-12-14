//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,q;
    cin >> n >> q;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    int res = 0;
    for (int i=1;i<=n;i++){
        if (__builtin_popcount(a[i])&1^1){
            res++;
        }
    }

    cout << res << ' ';
    while (q--){
        int p,x;
        cin >> p >> x;

        if (__builtin_popcount(a[p])&1^1){
            res--;
        }
        a[p] = x;
        if (__builtin_popcount(a[p])&1^1){
            res++;
        }

        cout << res << ' ';
    }
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
    