//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;

    vector<int> p(n+1,-1);
    for (int i=2;i<=n;i++){
        cin >> p[i];
    }

    int m;
    cin >> m;

    vector<int> a(m+1);
    for (int i=1;i<=m;i++){
        cin >> a[i];
    }
    sort(a.begin()+1,a.end());

    cout << m-1 << ' ';
    for (int i=2;i<=m;i++){
        cout << a[i] << ' ';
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
    