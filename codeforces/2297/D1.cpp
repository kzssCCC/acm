//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,m;
    cin >> n >> m;
    vector<int> a(n+1);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    if (n==1){
    	cout << a[1] << "\n";
    	return;
    }
    ll A = accumulate(a.begin()+1,a.end(),0ll);
    ll N = (ll)n*(m-1);
    ll g = __gcd(n-1,m);
    A %= g;
    ll res = A+((N-A)/g*g);
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}