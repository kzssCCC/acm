//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    for (int i=2;i<=n;i++){
        if ((n+1)%i==0){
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
    