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

    int sum = 0;
    int f = 1;
    for (int i=n;i>=1;i--){
        sum += f*a[i]*2;
        f = -f;
    }

    if (f==1){
        cout << -sum/2 << '\n';
    }
    else{
        cout << sum/2 << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}
