//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n;
    cin >> n;
    array<string,2> s;
    for (int i=0;i<2;i++){
    	cin >> s[i];
    	s[i] = ' '+s[i];
    }
    vector<int> dp(4,-inf),ndp(4,-inf);
    dp[0] = 0;
    auto valid = [&](int i,int u){
    	if (u&1 && s[0][i]=='#' || u>>1&1 && s[1][i]=='#' || u==3) return false;
    	return true;
    };
    auto validtw = [&](int u,int v){
    	if (u&1 && v&1 || u>>1&1 && v>>1&1) return false;
    	return true;
    };
    for (int i=1;i<=n;i++){
    	fill(ndp.begin(),ndp.end(),-inf);
    	for (int u=0;u<4;u++){
    		if (!valid(i,u)) continue;
    		for (int v=0;v<4;v++){	
    			if (dp[v]==-inf || !valid(i-1,v) || !validtw(u,v)) continue;
    			ndp[u] = max(ndp[u],dp[v]+__builtin_popcount(u));
    		}
    	}
    	swap(dp,ndp);
    }
    int res = *max_element(dp.begin(),dp.end());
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