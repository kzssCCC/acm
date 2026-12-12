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
    sort(a.begin()+1,a.end());
    if (a[n]!=9) cout << -1 << "\n";
    else cout << a[1] << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}