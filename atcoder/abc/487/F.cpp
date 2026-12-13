//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
    int n,k;
    cin >> n >> k;
    vector<vector<int>> adj(n+1);
    for (int i=0;i<n-1;i++){
    	int u,v;
    	cin >> u >> v;
    	adj[u].push_back(v);
    	adj[v].push_back(u);
    }

    vector<ll> C(n+1);
    for (int i=1;i<=n;i++){
    	cin >> C[i];
    }

    vector<array<ll,2>> dp(n+1,{INF,INF});
    function<void(int,int)> dfs = [&](int u,int fa){
    	vector<int> child;
    	for (auto& v:adj[u]){
    		if (v==fa) continue;
    		child.push_back(v);
    		dfs(v,u);
    	}

    	sort(child.begin(),child.end(),[&](int i,int j){
    		return dp[i][1]-dp[i][0]>dp[j][1]-dp[j][0];
    	});

    	{
    		auto cal = [&](int cnt){
    			ll sum = cnt*C[u];
    			for (int i=0;i<child.size();i++){
    				if (i<cnt*k) sum += dp[child[i]][0];
    				else sum += dp[child[i]][1];
    			}
    			return sum;
    		};

    		int l = 1, r = (child.size()+k-1)/k;
    		while (l<=r){
    			int mid = l+r >> 1;
    			if (cal(mid)<cal(mid-1)) l = mid+1;
    			else r = mid-1;
    		}
    		dp[u][0] = min(dp[u][0],cal(r));
    	}
    	{
    		auto cal = [&](int cnt){
    			ll sum = cnt*C[u];
    			for (int i=0;i<child.size();i++){
    				if (i<cnt*k-1) sum += dp[child[i]][0];
    				else sum += dp[child[i]][1];
    			}
    			return sum;
    		};

    		int l = 2, r = child.size()/k+1;
    		while (l<=r){
    			int mid = l+r >> 1;
    			if (cal(mid)<cal(mid-1)) l = mid+1;
    			else r = mid-1;
    		}
    		r = max(1,r);
    		dp[u][1] = min(dp[u][1],cal(r));
    	}
    };
    dfs(1,-1);

    cout << dp[1][0] << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}