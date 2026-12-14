//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;

    vector<int> a(n+1),b(m+1);
    for (int i=1;i<=n;i++){
        cin >> a[i];
    }
    for (int i=1;i<=m;i++){
        cin >> b[i];
    }

    ll t1=a[n],t2=b[m];
    for (int i=2;i<=n;i++){
        t1 += a[i-1]-a[i]+1;
    }
    for (int i=2;i<=m;i++){
        t2 += b[i-1]-b[i]+1;
    }

    if (t1>=t2){
        cout << 1 << '\n';
    }
    else{
        cout << 2 << '\n';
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
    