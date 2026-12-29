//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    ll n,m;
    cin >> n >> m;
    if (n>=m){
    	cout << n-m << '\n';
    	return;
    }
    ll res = INF;
    ll l = 1;
    while (l<=n){
    	ll r = min(n,(m-1)/((m-1)/l));
    	ll cur = n-m+(m-1)/l*l;
    	res = min(res,cur);
    	l = r+1;
    }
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