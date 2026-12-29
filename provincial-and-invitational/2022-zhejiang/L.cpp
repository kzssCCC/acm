//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
   	vector<ll> a(n+1);
   	for (int i=1;i<=n;i++){
   		cin >> a[i];
   	} 
   	sort(a.begin()+1,a.end());
   	int mx = 0; ll pre = 0;
   	for (int i=1;i<=n;i++){
   		pre += a[i];
   		int pos = upper_bound(a.begin()+1,a.begin()+i+1,pre/i)-a.begin();
   		mx = max(mx,i-pos+1);
   	}
   	cout << mx << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}