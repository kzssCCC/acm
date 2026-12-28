//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int inf = 2e9;

void solve(){
   	int n,q;
   	cin >> n >> q;
   	vector<vector<int>> ev(n+1,{0});
   	map<int,char> mp;
   	for (int i=1;i<=q;i++){
   		int op;
   		cin >> op;
   		if (op==1){
   			int x;
   			cin >> x;
   			ev[x].push_back(i);
   		}
   		else{
   			char c;
   			cin >> c;
   			mp[i] = c;
   		}
   	}
   	string res = "";
   	for (int i=1;i<=n;i++){
   		char ch = 'a';
   		ev[i].push_back(inf);
   		for (int j=1;j<ev[i].size();j+=2){
   			auto it = mp.lower_bound(ev[i][j]);
   			if (it!=mp.begin()){
   				it--;
   				if (it->first>ev[i][j-1]) ch = it->second;
   			}
   		}
   		res += ch;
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