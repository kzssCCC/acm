//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
    int n,k;
    cin >> n >> k;
    cout << "Second" << endl;
 	vector<vector<int>> g(n+1,vector<int>(n+1,1));
 	for (int i=1;i<=n;i++){
 		g[i][i] = 0;
 	}
 	while (1){
 		int i,j;
 		cin >> i >> j;
 		if (i==0) break;
 		cout << j << endl;
 		for (int x=1;x<=n && j;x++){
 			if (g[i][x]){
 				cout << x << ' ';
 				g[i][x] = g[x][i] = 0;
 				j--;
 			}
 		}
 		cout << endl;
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