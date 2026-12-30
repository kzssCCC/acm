//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n;
    cin >> n;
    vector<int> p(n+1);
    for (int i=1;i<=n;i++){
    	cin >> p[i];
    }
    vector<vector<int>> next(21,vector<int>(n+1));
    next[0] = p;
    for (int k=1;k<=20;k++){
    	for (int i=1;i<=n;i++){
    		next[k][i] = next[k-1][next[k-1][i]];
    	}
    }
  	vector<int> cnt(n+1);
  	for (int i=1;i<=n;i++){
  		cnt[next[20][i]]++;
  	}  
  	ll res = 0;
  	for (int i=1;i<=n;i++){
  		res += (ll)cnt[i]*(cnt[i]-1)/2;
  	}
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