//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<int> x(n+1),y(n+1);
    for (int i=1;i<=n;i++){
    	cin >> x[i] >> y[i];
    }
    int X = *max_element(x.begin()+1,x.end());
    int Y = *max_element(y.begin()+1,y.end());
    vector<vector<int>> dp(X+2,vector<int>(Y+2)),a(X+1,vector<int>(Y+1));
    for (int i=1;i<=n;i++){
    	a[x[i]][y[i]]++;
    }
    for (int u=X;u>=1;u--){
    	for (int v=Y;v>=1;v--){
    		dp[u][v] = max({dp[u+1][v]+a[u][v],dp[u][v+1]+a[u][v],dp[u+1][v+1]+a[u][v]});
    	}
    }
    cout << dp[1][1] << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}