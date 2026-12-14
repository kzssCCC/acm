//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n;
    cin >> n;
    vector<int> X(n+1),Y(n+1);
    vector<ll> Z(n+1),pre(n+1);
    for (int i=1;i<=n;i++){
    	cin >> X[i] >> Y[i] >> Z[i];
    	pre[i] = pre[i-1]+Z[i];
    }

    vector<ll> dp(n+1);
    vector<vector<ll>> f(500,vector<ll>(500,INF));
    for (int y=0;y<500;y++){
    	f[0][y] = y*y;
    }
    for (int i=1;i<=n;i++){
    	ll minn = INF;
    	for (int x=0;x<500;x++){
    		if (f[x][Y[i]]!=INF) minn = min(minn,(ll)(X[i]-x)*(X[i]-x)+f[x][Y[i]]);
    	}
    	dp[i] = minn+pre[i-1];
    	ll val = dp[i]-pre[i];
    	for (int y=0;y<500;y++){
    		f[X[i]][y] = min(f[X[i]][y],val+(ll)(y-Y[i])*(y-Y[i]));
    	}
    }

    ll res = INF;
    for (int i=0;i<=n;i++){
    	res = min(res,dp[i]+pre[n]-pre[i]);
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}