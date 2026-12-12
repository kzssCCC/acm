//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
   	int n; string s;
   	cin >> n >> s;
   	s = ' '+s;
   	map<char,char> mp;
   	mp['R'] = 'L';
   	mp['L'] = 'R';
   	mp['U'] = 'D';
   	mp['D'] = 'U';
   	vector<string> wait;
   	{
   		int l = 1;
   		while (l<=n){
   			int r = l+1;
   			string temp = "";
   			temp += s[l];
   			temp += mp[s[l]];
   			string cur = "";
   			cur += s[l];
   			while (r<=n && (s[r]==temp[0] || s[r]==temp[1])){
   				cur += s[r];
   				r++;
   			}
   			wait.push_back(cur);
   			l = r;
   		}
   	}

   	ll res = 0;
   	for (auto& t:wait){
   		for (int i=1;i<t.size();i++){
   			if (t[i]!=t[i-1]) res += i;
   		}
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