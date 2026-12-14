//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> a(n+1),idx(n+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
        idx[a[i]] = i;
    }

    for (int i=n;i>=2;i-=2){
        if ((idx[i]&1)==(idx[i-1]&1)){
            cout << "NO" << '\n';
            return;
        }
    }

    cout << "YES" << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}