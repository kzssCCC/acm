//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n; ll m,k;
    cin >> n >> m >> k;
    vector<pair<ll,ll>> a(n+1);
    vector<pair<ll,int>> ev;
    for (int i=1;i<=n;i++){
    	ll l,r;
    	cin >> l >> r;
    	a[i] = {l,r};
    	ev.push_back({l,-1});
    	ev.push_back({r+1,1});
    	ev.push_back({l-m,1});
    	ev.push_back({r-m+1,-1});
    }
    sort(ev.begin(),ev.end());
    ll cur = 0;
    {
    	int x = 1;
    	while (x<=n && a[x].first<=m){
    		cur += min(m,a[x].second)-a[x].first+1;
    		x++;
    	}
    }
    int j = 0;
    ll s = 1, d = 0;
    while (1){
   		while (j<ev.size() && ev[j].first<=s){
   			d += ev[j].second;
   			j++;
   		} 	
   		if (j==ev.size()) break;
   		ll t = ev[j].first;
   		ll next = cur+(t-s)*d;
   		if (min(cur,next)<=k && max(cur,next)>=k){
   			if (d==0){
   				cout << s << '\n'; 
   			}
   			else{
	   			ll delta = (k-cur)/d;
	   			cout << s+delta << "\n";
   			}
   			return;
   		}
   		cur = next;
   		s = t;
    }
    cout << -1 << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}