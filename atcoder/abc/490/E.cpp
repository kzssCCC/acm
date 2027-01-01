//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;
    vector<ll> a(n+2),d(n+2);
    for (int i=1;i<=n;i++){
    	cin >> a[i];
    }
    vector<int> minus;
    for (int i=1;i<=n+1;i++){
    	d[i] = a[i]-a[i-1];
    	if (d[i]<0) minus.push_back(i);
    }
    ll res = 0;
    int j = 0;
   	for (int i=1;i<=n+1;i++){
   		assert(d[i]>=0);
   		res += d[i];
   		while (d[i]>0 && j<minus.size() && i+k>=minus[j]){
   			assert(i<minus[j]);
   			ll take = min(d[i],-d[minus[j]]);
   			d[i] -= take;
   			d[minus[j]] += take;
   			if (d[minus[j]]==0) j++;
   			else break;
   		}
   		if (d[i]>0){
   			assert(i+k<=n+1);
   			d[i+k] += d[i];
   		}
   	}
   	cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}