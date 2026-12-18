//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
	int k;
	cin >> k;
	vector<pair<int,int>> A,B;
	for (int t=1;t<=k;t++){
		int n;
		cin >> n;
		if (n==1){
			B.push_back({t,1});
			continue;
		}
		vector<vector<int>> adj(n+1);
		vector<int> deg(n+1);
		for (int i=0;i<n-1;i++){
			int u,v;
			cin >> u >> v;
			adj[u].push_back(v);
			adj[v].push_back(u);
			deg[u]++, deg[v]++;
		}
		int x = 1;
		while (x<=n && deg[x]>1) x++;
		A.push_back({t,adj[x][0]});
	}
	if (A.empty()){
		for (int i=1;i<B.size();i++){
			cout << B[0].first << ' ' << B[0].second << " " << B[i].first << ' ' << B[i].second << '\n';
		}
	}
	else{
		for (int i=1;i<A.size();i++){
			cout << A[0].first << ' ' << A[0].second << " " << A[i].first << " " << A[i].second << '\n';
		}
		for (int i=0;i<B.size();i++){
			cout << A[0].first << " " << A[0].second << ' ' << B[i].first << ' ' << B[i].second << '\n';
		}
	}
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}