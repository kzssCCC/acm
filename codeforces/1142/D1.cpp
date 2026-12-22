//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n;
    cin >> n;
    vector<ll> X(n+1),H(n+1);
    for (int i=1;i<=n;i++){
    	cin >> X[i] >> H[i];
    }
    vector<array<int,2>> p(n+1,{inf,inf});
    map<ll,int> mp;
    for (int i=n;i>=1;i--){
    	if (!mp.empty()){
    		if (H[i]+X[i]>=H[n]+X[n]) p[i][0] = n;
    		else{
    			ll S = H[i]+X[i];
				auto it = mp.upper_bound(S);
				if (it!=mp.begin()){
					it--;
					p[i][0] = it->second;
				}
    		}
    	}
    	if (!mp.empty()){
    		if (H[i]+X[i]+1>=H[n]+X[n]) p[i][1] = n;
    		else{
    			ll S = H[i]+X[i]+1;
				auto it = mp.upper_bound(S);
				if (it!=mp.begin()){
					it--;
					p[i][1] = it->second;
				}
    		}
    	}
    	mp[H[i]+X[i]] = i;
    }

    vector<int> dis(n+1,inf);
    dis[1] = 0;
    for (int i=1;i<=n;i++){
    	if (dis[i]!=inf){
    		if (p[i][0]!=inf) dis[p[i][0]] = min(dis[p[i][0]],dis[i]);
    		if (p[i][1]!=inf) dis[p[i][1]] = min(dis[p[i][1]],dis[i]+1);
    	}
    }

    if (dis[n]==inf) cout << -1 << "\n";
    else cout << dis[n] << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}