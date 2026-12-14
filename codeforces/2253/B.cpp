//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }

    int res = 0;
    int l = 1;
    while (l<=n){
        int r = l+1;
        while (r<=n && a[r]==a[l]){
            r++;
        }
        res++;
        l = r;
    }

    for (int i=1;i+3<=n;i++){
        if (a[i]==a[i+1] && a[i+2]==a[i+3] && a[i+1]!=a[i+2]){
            cout << res+2 << '\n';
            return;
        }
    }

    for (int i=1;i+2<=n;i++){
        if (a[i]==a[i+1] && a[i+1]!=a[i+2] && (i+3>n || a[i+3]!=a[i]) || a[i+1]==a[i+2] && a[i]!=a[i+1] && (i-1<1 || a[i-1]!=a[i+1])){
            cout << res+1 << '\n';
            return;
        }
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
    