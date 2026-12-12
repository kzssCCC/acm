//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll INF = 9e18;

void solve(){
	int n,m;
	cin >> n >> m;

	vector<int> C(n+1),V(n+1);
	for (int i=1;i<=n;i++){
		cin >> C[i] >> V[i];
	}

	vector<int> ord(n+1);
	iota(ord.begin()+1,ord.end(),1);
	sort(ord.begin()+1,ord.end(),[&](int i,int j){
		return C[i]<C[j];
	});

	vector<ll> pre(n+1);
	for (int i=1;i<=n;i++){
		pre[i] = pre[i-1]+V[ord[i]];
	}

	vector<ll> res(m+1,-INF);
	vector<vector<ll>> dp(n+1,vector<ll>(m+1,-INF)),f(n+1,vector<ll>(m+1,-INF));
	dp[0][0] = 0;
	fill(f[0].begin(),f[0].end(),0);
	int pred = m, i = n;
	for (int d=m;d>=0;d--){
		while (i>=1 && C[ord[i]]>d){
			int delta = pred-d;
			vector<vector<ll>> ndp(n+1,vector<ll>(m+1,-INF));
			for (int k=n;k>=0;k--){
				for (int j=m;j>=0;j--){
					if (dp[k][j]==-INF) continue;
					if (j+(ll)delta*k<=m) ndp[k][j+delta*k] = max(ndp[k][j+delta*k],dp[k][j]);
					if (k+1<=n && j+(ll)delta*k+C[ord[i]]-d<=m) ndp[k+1][j+(ll)delta*k+C[ord[i]]-d] = max(ndp[k+1][j+(ll)delta*k+C[ord[i]]-d],dp[k][j]+V[ord[i]]);
				}
			}
			swap(dp,ndp);
			for (int k=0;k<=n;k++){
				for (int j=0;j<=m;j++){
					f[k][j] = max(j-1>=0?f[k][j-1]:-INF,dp[k][j]);
				}
			}
			pred = d;
			i--;
		}

		ll mx = -INF; int delta = pred-d;
		for (int k=0;k<=n;k++){ 
			if (m-(ll)delta*k>=0) mx = max(mx,f[k][m-delta*k]);
		}
		res[d] = pre[i]+mx;
	}

	for (int d=0;d<=m;d++){
		cout << res[d] << "\n";
	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}