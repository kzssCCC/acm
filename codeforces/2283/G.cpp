//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
	int n,m,q;
	cin >> n >> m >> q;
	vector<int> K(n);
	for (int i=0;i<n;i++){
		cin >> K[i];
	}    
	vector<int> in(n);
	for (int i=0;i<m;i++){
		int u,v;
		cin >> u >> v;
		u--, v--;
		in[v] |= 1<<u;
	}

	vector<int> next(1<<n);
	for (int mask=0;mask<1<<n;mask++){
		int nmask = 0;
		for (int v=0;v<n;v++){
			if (__builtin_popcount(in[v]&mask)>=K[v]) nmask |= 1<<v;
		}
		next[mask] = nmask;
	}

	vector<vector<int>> st(61,vector<int>(1<<n));
	st[0] = next;
	for (int k=1;k<61;k++){
		for (int u=0;u<1<<n;u++){
			st[k][u] = st[k-1][st[k-1][u]];
		}
	}

	vector<int> a(n+1),minn(n+1);
	vector<pair<int,int>> wait;
	while (q--){
		ll t;
		cin >> t;	
		for (int i=1;i<=n;i++){
			cin >> a[i];
		}
		fill(minn.begin()+1,minn.end(),inf);
		wait.clear();
		for (int i=1;i<=n;i++){
			int x = a[i];
			int mask = 0;
			for (int v=0;v<n;v++){
				if (a[v+1]<=x) mask |= 1<<v;
			}
			wait.push_back({mask,x});
		}

		for (int k=60;k>=0;k--){
			if (t>>k&1){
				for (auto& [mask,x]:wait){
					mask = st[k][mask];
				}
			}
		}

		for (auto& [mask,x]:wait){
			for (int v=0;v<n;v++){
				if (mask>>v&1) minn[v+1] = min(minn[v+1],x);
			}
		}

		for (int i=1;i<=n;i++){
			cout << minn[i] << " \n"[i==n];
		}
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