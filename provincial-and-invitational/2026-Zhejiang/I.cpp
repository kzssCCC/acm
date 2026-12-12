//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
    int n,m;
    cin >> n >> m;
    vector<vector<int>> a(n+1,vector<int>(m+1));
    for (int i=1;i<=n;i++){
    	for (int j=1;j<=m;j++){
    		cin >> a[i][j];
    	}
    	sort(a[i].begin()+1,a[i].end());
    }

    ll res = 0;
    for (int j=1;j<=m;j++){
    	int minn = inf;
    	for (int i=1;i<=n;i++){
    		minn = min(minn,a[i][j]);
    	}
    	res += minn;
    }
    cout << res << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) solve();

    return 0;
}