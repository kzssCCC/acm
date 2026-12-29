//author:kzssCCC

#include <bits/stdc++.h>
using namespace std;
using ll = long long;


void solve(){
   	string s,t;
   	cin >> s;
   	for (int i=0;i<s.size();i++){
   		if (i+2<s.size() && s[i]=='c' && s[i+1]=='j' && s[i+2]=='b'){
   			t += "cjb,";
   			i += 2;
   		}
   		else{
   			t += s[i];
   		}
   	}
   	cout << t << "\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while (t--) solve();

    return 0;
}