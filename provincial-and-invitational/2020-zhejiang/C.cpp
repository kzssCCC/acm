//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
	int n,m;
	cin >> n >> m;
	vector<string> s(n+1);
	for (int i=1;i<=n;i++){
		cin >> s[i];
		s[i] = ' '+s[i];
	}
	map<string,int> mp;
	for (int i=1;i<=m;i++){
		string t; int v;
		cin >> t >> v;
		mp[t] = v;
	}
	ll res = 0;
	for (int i=1;i<=n;i++){
		int l = 1;
		while (l<=n){
			if (s[i][l]=='#'){
				l++;
				continue;
			}
			int r = l;
			string cur = "";
			while (r<=n && s[i][r]!='#'){
				cur += s[i][r];
				r++;
			}
			auto it = mp.find(cur);
			if (it==mp.end()){
				cout << -1 << '\n';
				return;
			}
			res += it->second;
			l = r;
		}
	}
	for (int j=1;j<=n;j++){
		int l = 1;
		while (l<=n){
			if (s[l][j]=='#'){
				l++;
				continue;
			}
			int r = l;
			string cur = "";
			while (r<=n && s[r][j]!='#'){
				cur += s[r][j];
				r++;
			}
			auto it = mp.find(cur);
			if (it==mp.end()){
				cout << -1 << '\n';
				return;
			}
			res += it->second;
			l = r;
		}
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